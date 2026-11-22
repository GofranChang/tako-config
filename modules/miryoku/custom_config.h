// Copyright 2021 Manna Harbour
// https://github.com/manna-harbour/miryoku

#define MIRYOKU_ALPHAS_QWERTY

#define MIRYOKU_NAV_VI

// Base E: tap letter, hold touchpad scroll; Z restores its Button-layer hold.
#define MIRYOKU_LAYER_BASE \
&kp Q,             &kp W,             &tako_e_scroll 0 E,             &kp R,             &kp T,             &kp Y,             &kp U,             &kp I,             &kp O,             &kp P,             \
U_MT(LGUI, A),     U_MT(LALT, S),     U_MT(LCTRL, D),    U_MT(LSHFT, F),    &kp G,             &kp H,             U_MT(LSHFT, J),    U_MT(LCTRL, K),    U_MT(LALT, L),     U_MT(LGUI, SQT),   \
U_LT(U_BUTTON, Z), U_MT(RALT, X),     &kp C,             &kp V,             &kp B,             &kp N,             &kp M,             &kp COMMA,         U_MT(RALT, DOT),   U_LT(U_BUTTON, SLASH),\
U_NP,              U_NP,              U_LT(U_MEDIA, ESC),U_LT(U_NAV, SPACE),U_LT(U_MOUSE, TAB),U_LT(U_SYM, RET),  U_LT(U_NUM, BSPC), U_LT(U_FUN, DEL),  U_NP,              U_NP

// Windows boots by default. tako_modes.dtsi reuses these layers for Mac.
#define MIRYOKU_CLIPBOARD_WIN
#define U_OS_SWITCH &to 10
#define U_WORD_PREV &kp LC(LEFT)
#define U_WORD_NEXT &kp LC(RIGHT)

#define MIRYOKU_LAYER_NAV \
U_BOOT, &u_to_U_TAP, &u_to_U_EXTRA, &u_to_U_BASE, U_WORD_PREV, U_RDO, U_PST, U_CPY, U_CUT, U_UND, \
&kp LGUI, &kp LALT, &kp LCTRL, &kp LSHFT, U_WORD_NEXT, &kp LEFT, &kp DOWN, &kp UP, &kp RIGHT, &u_caps_word, \
U_NA, &kp RALT, &u_to_U_NUM, &u_to_U_NAV, U_NA, &kp HOME, &kp PG_DN, &kp PG_UP, &kp END, &kp INS, \
U_NP, U_NP, U_NA, U_NA, U_NA, &kp RET, &kp BSPC, &kp DEL, U_NP, U_NP

// Tako overrides: output toggle works even with Shift held; Sym uses physical I/comma/dot.
#define MIRYOKU_LAYER_MEDIA \
U_BOOT,                &u_to_U_TAP,           &u_to_U_EXTRA,         &u_to_U_BASE,          U_NA,                  U_RGB_EFF,             U_RGB_HUI,             U_RGB_SAI,             U_RGB_BRI,             U_OS_SWITCH, \
&kp LGUI,              &kp LALT,              &kp LCTRL,             &kp LSHFT,             U_NA,                  &kp C_PREV,            &kp C_VOL_DN,          &kp C_VOL_UP,          &kp C_NEXT,            U_EP_TOG, \
U_NA,                  &kp RALT,              &u_to_U_FUN,           &u_to_U_MEDIA,         U_NA,                  &u_bt_sel_0,           &u_bt_sel_1,           &u_bt_sel_2,           &u_bt_sel_3,           &out OUT_TOG, \
U_NP,                  U_NP,                  U_NA,                  U_NA,                  U_NA,                  &kp C_STOP,            &kp C_PP,              &kp C_MUTE,            U_NP,                  U_NP

#define MIRYOKU_LAYER_SYM \
&kp LBRC,              &kp AMPS,              &kp ASTRK,             &kp LPAR,              &kp RBRC,              U_NA,                  &u_to_U_BASE,          &kp ESC,               &u_to_U_TAP,           U_BOOT, \
&kp COLON,             &kp DLLR,              &kp PRCNT,             &kp CARET,             &kp PLUS,              U_NA,                  &kp LSHFT,             &kp LCTRL,             &kp LALT,              &kp LGUI, \
&kp TILDE,             &kp EXCL,              &kp AT,                &kp HASH,              &kp PIPE,              U_NA,                  &u_to_U_SYM,           &kp LPAR,              &kp RPAR,              U_NA, \
U_NP,                  U_NP,                  &kp LPAR,              &kp RPAR,              &kp UNDER,             U_NA,                  U_NA,                  U_NA,                  U_NP,                  U_NP

// Mouse Q/T adjust pointer speed; A/G adjust scroll; E holds scroll.
// Keep Miryoku clipboard, movement and wheel keys; A is a speed control.
#define MIRYOKU_LAYER_MOUSE \
&ptr_spd 0 3, &u_to_U_TAP, &drgscrl, &u_to_U_BASE, &ptr_spd 0 4, U_RDO, U_PST, U_CPY, U_CUT, U_UND, \
&ptr_spd 1 3, &kp LALT, &kp LCTRL, &kp LSHFT, &ptr_spd 1 4, U_MS_L, U_MS_D, U_MS_U, U_MS_R, &ptr_spd 1 3, \
U_NA, &kp RALT, &u_to_U_SYM, &u_to_U_MOUSE, U_NA, U_WH_L, U_WH_D, U_WH_U, U_WH_R, &ptr_spd 1 4, \
U_NP, U_NP, U_NA, &tako_pointer_reset, U_NA, U_BTN2, U_BTN1, U_BTN3, U_NP, U_NP
