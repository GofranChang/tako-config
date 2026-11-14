/* SPDX-License-Identifier: MIT */
#include <zephyr/sys/atomic.h>
#include <zmk/drag_scroll.h>
#include "cirque_scroll_axis.h"
static atomic_t session;
/* Only the receiver input thread owns the classifier state. */
static struct tako_scroll_axis state;
void tako_scroll_axis_reset(void) { atomic_inc(&session); }
void tako_scroll_axis_filter(int16_t *x, int16_t *y) {
    tako_scroll_axis_apply(&state, zmk_drag_scroll_is_enabled(),
                          (uint32_t)atomic_get(&session), x, y);
}
