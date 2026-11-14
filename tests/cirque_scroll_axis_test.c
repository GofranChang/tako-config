/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include "cirque_scroll_axis.h"
static void check(struct tako_scroll_axis *s, bool enabled, uint32_t session,
                  int16_t x, int16_t y, int16_t want_x, int16_t want_y) {
    tako_scroll_axis_apply(s, enabled, session, &x, &y);
    assert(x == want_x && y == want_y);
}
int main(void) {
    struct tako_scroll_axis s = {0};
    check(&s, false, 0, 13, -8, 13, -8); /* ordinary pointer passes through */
    check(&s, true, 1, 1, 3, 0, 0); /* reject initial jitter */
    check(&s, true, 1, 1, 3, 0, 6); /* choose vertical, preserve pending Y */
    check(&s, true, 1, 50, -7, 0, -7); /* never switch during this hold */
    check(&s, true, 3, -9, 1, -9, 0); /* release/press without intervening motion */
    check(&s, true, 3, 4, 90, 4, 0);
    check(&s, false, 4, 6, 8, 6, 8); /* releasing Z restores pointer */
    check(&s, true, 5, 6, 6, 0, 0); /* ambiguous diagonal waits briefly */
    check(&s, true, 5, 6, 6, 0, 12); /* tie resolves to vertical */
    check(&s, true, 6, 0, -6, 0, -6);
    check(&s, true, 7, 11, 10, 0, 0);
    check(&s, true, 7, INT16_MAX, 0, INT16_MAX, 0); /* accumulation saturates */
    check(&s, true, 8, -11, -10, 0, 0);
    check(&s, true, 8, INT16_MIN, 0, INT16_MIN, 0);
    return 0;
}
