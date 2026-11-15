/* SPDX-License-Identifier: MIT */
#include <zephyr/sys/atomic.h>
#include <zmk/drag_scroll.h>
#include <zmk/keymap.h>
#include "cirque_scroll_axis.h"
static atomic_t session;
/* Only the receiver input thread owns the classifier state. */
static struct tako_scroll_axis state;
static struct tako_pointer_precision precision;
void tako_scroll_axis_reset(void) { atomic_inc(&session); }
void tako_scroll_axis_filter(int16_t *x, int16_t *y) {
    uint32_t current_session = (uint32_t)atomic_get(&session);
    tako_scroll_axis_apply(&state, zmk_drag_scroll_is_enabled(), current_session, x, y);
    /* Miryoku Win Mouse = 5, Mac Mouse = 15; all other layers retain full speed. */
    zmk_keymap_layer_index_t layer = zmk_keymap_highest_layer_active();
    tako_pointer_precision_apply(&precision, layer == 5 || layer == 15,
                                 current_session, x, y);
}

uint32_t tako_scroll_axis_generation(void) { return (uint32_t)atomic_get(&session); }
