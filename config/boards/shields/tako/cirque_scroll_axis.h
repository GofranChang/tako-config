/* SPDX-License-Identifier: MIT */
#pragma once
#include <stdint.h>
#include <stdbool.h>
struct tako_scroll_axis { uint32_t session; int32_t x, y; uint8_t axis; };
static inline void tako_scroll_axis_apply(struct tako_scroll_axis *s, bool enabled,
                                         uint32_t session, int16_t *x, int16_t *y) {
    if (!enabled || s->session != session) {
        *s = (struct tako_scroll_axis){.session = session};
    }
    if (!enabled) { return; }
    if (!s->axis) {
        s->x += *x; s->y += *y;
        int32_t ax = s->x < 0 ? -s->x : s->x;
        int32_t ay = s->y < 0 ? -s->y : s->y;
        int32_t largest = ax > ay ? ax : ay;
        if (largest < 6 || (largest < 12 && ax * 2 < ay * 3 && ay * 2 < ax * 3)) {
            *x = 0; *y = 0; return;
        }
        s->axis = ax > ay ? 1 : 2;
        *x = (int16_t)(s->x > INT16_MAX ? INT16_MAX : (s->x < INT16_MIN ? INT16_MIN : s->x));
        *y = (int16_t)(s->y > INT16_MAX ? INT16_MAX : (s->y < INT16_MIN ? INT16_MIN : s->y));
    }
    if (s->axis == 1) { *y = 0; } else { *x = 0; }
}
void tako_scroll_axis_reset(void);
void tako_scroll_axis_filter(int16_t *x, int16_t *y);

/* Half-resolution precision mode, retaining fractional movement per axis. */
struct tako_pointer_precision {
    uint32_t session;
    bool fine;
    int32_t x, y;
};
static inline void tako_pointer_precision_apply(struct tako_pointer_precision *s,
                                               bool fine, uint32_t session,
                                               int16_t *x, int16_t *y) {
    if (s->session != session || s->fine != fine) {
        *s = (struct tako_pointer_precision){.session = session, .fine = fine};
    }
    if (!fine) { return; }
    int32_t sx = *x + s->x, sy = *y + s->y;
    *x = sx / 2; *y = sy / 2;
    s->x = sx % 2; s->y = sy % 2;
}

uint32_t tako_scroll_axis_generation(void);
