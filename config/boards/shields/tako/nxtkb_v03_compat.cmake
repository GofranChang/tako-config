include_guard(GLOBAL)

# Sweep-Pro uses a newer endpoint API and Zephyr's 3-argument input callback.
# Generate API and scroll-fraction adapters so the pinned driver remains untouched and ZMK,
# the EC module and both display modules can stay on their tested v0.3 base.
function(tako_nxtkb_v03_compat)
  get_target_property(sources app SOURCES)
  set(adapted "")
  set(adapter_count 0)
  foreach(source IN LISTS sources)
    if(NOT CONFIG_ZMK_POINTING AND source MATCHES "/cirque-input-module/src/")
      # settings_reset has no pointing devices or behaviors; upstream adds
      # helper sources unconditionally, so omit them in that target only.
      continue()
    endif()
    if(source MATCHES "/cirque-input-module/src/(behaviors/behavior_(pointing_speed|cirque_mode)|input_processor_drag_scroll)\\.c$")
      file(READ "${source}" content)
      if(source MATCHES "behavior_pointing_speed")
        string(REPLACE "zmk_endpoint_get_selected()" "zmk_endpoints_selected()" content "${content}")
      elseif(source MATCHES "input_processor_drag_scroll")
        string(REPLACE "zmk_endpoint_send_mouse_report()" "zmk_endpoints_send_mouse_report()" content "${content}")
        if(CONFIG_SHIELD_TAKO_CIRQUE_RECEIVER)
          # ZMK v0.3 processor remainders are int16, too narrow for Q16 scroll.
          # Keep full-width independent wheel fractions, reset on Z/layer changes.
          set(data_anchor "\tint32_t inertia_wheel;")
          set(scale_anchor "\tuint32_t speed_q16 = zmk_pointing_speed_get_multiplier_q16(ZMK_POINTING_SPEED_TARGET_SCROLL);")
          foreach(anchor IN ITEMS data_anchor scale_anchor)
            string(FIND "${content}" "${${anchor}}" found)
            if(found EQUAL -1)
              message(FATAL_ERROR "Pinned scroll fraction anchor missing: ${anchor}")
            endif()
          endforeach()
          string(REPLACE "${data_anchor}" "${data_anchor}\n\tint64_t wheel_fraction, hwheel_fraction;\n\tuint32_t scroll_session;\n\tuint8_t scroll_layer;" content "${content}")
          string(REPLACE "\t\t\t\t  struct zmk_input_processor_state *state)" "\t\t\t\t  struct zmk_input_processor_state *state, struct drag_scroll_data *data)" content "${content}")
          string(REPLACE "cfg, state);" "cfg, state, data);" content "${content}")
          set(fraction_setup [=[	ARG_UNUSED(state);
	uint32_t generation = tako_scroll_axis_generation();
	uint8_t layer = zmk_keymap_highest_layer_active();
	if (data->scroll_session != generation || data->scroll_layer != layer) {
		data->wheel_fraction = 0;
		data->hwheel_fraction = 0;
		data->scroll_session = generation;
		data->scroll_layer = layer;
	}
	int64_t *fraction = event->code == INPUT_REL_HWHEEL ?
	                    &data->hwheel_fraction : &data->wheel_fraction;
]=])
          string(REPLACE "${scale_anchor}" "${fraction_setup}${scale_anchor}" content "${content}")
          string(REPLACE "if (state != NULL && state->remainder != NULL)" "if (true)" content "${content}")
          string(REPLACE "*state->remainder" "*fraction" content "${content}")
          string(REPLACE "clamp_to_i16(value_mul)" "value_mul" content "${content}")
          string(REPLACE "clamp_to_i16(value_mul - (linear_scaled * divisor))" "value_mul - (linear_scaled * divisor)" content "${content}")
          string(PREPEND content "#include \"cirque_scroll_axis.h\"\n#include <zmk/keymap.h>\n")
        endif()
      else()
        string(REPLACE "struct input_event *evt, void *user_data)" "struct input_event *evt)" content "${content}")
        string(REPLACE "ARG_UNUSED(user_data);" "" content "${content}")
        string(REPLACE "INPUT_CALLBACK_DEFINE(NULL, cirque_mode_status_input_listener, NULL);"
                       "INPUT_CALLBACK_DEFINE(NULL, cirque_mode_status_input_listener);" content "${content}")
      endif()
      get_filename_component(name "${source}" NAME)
      set(output "${PROJECT_BINARY_DIR}/tako-nxtkb-compat/${name}")
      file(MAKE_DIRECTORY "${PROJECT_BINARY_DIR}/tako-nxtkb-compat")
      file(WRITE "${output}" "/* Generated ZMK v0.3 API adapter. */\n${content}")
      list(APPEND adapted "${output}")
      math(EXPR adapter_count "${adapter_count} + 1")
    else()
      list(APPEND adapted "${source}")
    endif()
  endforeach()
  if(CONFIG_ZMK_POINTING AND NOT adapter_count EQUAL 3)
    message(FATAL_ERROR "Expected exactly three nxtkb v0.3 API adapters")
  endif()
  set_property(TARGET app PROPERTY SOURCES "${adapted}")
endfunction()
cmake_language(DEFER DIRECTORY "${ZEPHYR_BASE}" CALL tako_nxtkb_v03_compat)
