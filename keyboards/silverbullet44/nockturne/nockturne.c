/* Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include QMK_KEYBOARD_H
#include "mtch6102.h"
#include "lib/lib8tion/lib8tion.h"
#include <stdlib.h>

#ifndef NOCKTURNE_SCROLL_DIVISOR
#    define NOCKTURNE_SCROLL_DIVISOR 16 // pad movement (sum of both pads) per wheel step
#endif
#ifndef NOCKTURNE_PINCH_STEP
#    define NOCKTURNE_PINCH_STEP 32 // change of finger distance per zoom step
#endif
#ifndef NOCKTURNE_GESTURE_THRESHOLD
#    define NOCKTURNE_GESTURE_THRESHOLD 8 // movement before a two-finger gesture is decided
#endif
#ifndef NOCKTURNE_GESTURE_COOLDOWN_MS
#    define NOCKTURNE_GESTURE_COOLDOWN_MS 150 // pads stay ignored this long after both are released from a gesture
#endif
#ifndef NOCKTURNE_TAP_DRAG_TERM
#    define NOCKTURNE_TAP_DRAG_TERM 200 // a tap waits this long for the next touch before it clicks
#endif
#ifndef NOCKTURNE_TAP_DRAG_MOVE
#    define NOCKTURNE_TAP_DRAG_MOVE 8 // movement after tap + touch that starts a drag
#endif
#ifndef NOCKTURNE_DRAG_RELEASE_TERM
#    define NOCKTURNE_DRAG_RELEASE_TERM 300 // a lifted drag waits this long for the finger to come back
#endif
/* Cursor speed: pad movement * MULTIPLIER / DIVISOR (gestures are not affected). */
#ifndef NOCKTURNE_CURSOR_MULTIPLIER
#    define NOCKTURNE_CURSOR_MULTIPLIER 3
#endif
#ifndef NOCKTURNE_CURSOR_DIVISOR
#    define NOCKTURNE_CURSOR_DIVISOR 2
#endif
/* Keys sent for a pinch on macOS / iOS. */
#ifndef NOCKTURNE_ZOOM_IN_MAC
#    define NOCKTURNE_ZOOM_IN_MAC LGUI(KC_EQL)
#endif
#ifndef NOCKTURNE_ZOOM_OUT_MAC
#    define NOCKTURNE_ZOOM_OUT_MAC LGUI(KC_MINS)
#endif
/* Scrolling follows the fingers like a touchpad; define this for wheel-style direction. */
// #define NOCKTURNE_SCROLL_INVERT

typedef enum {
    GESTURE_NONE,      // fewer than two fingers
    GESTURE_UNDECIDED, // two fingers down, not moved enough yet
    GESTURE_SCROLL,    // both fingers move together
    GESTURE_PINCH,     // fingers move apart / together
} gesture_t;

static gesture_t gesture         = GESTURE_NONE;
static gesture_t last_gesture    = GESTURE_NONE; // the gesture whose fingers are being lifted
static bool      settling        = false;        // until both pads are released after a gesture
static uint16_t  settle_time     = 0;
static int16_t   acc_x           = 0;
static int16_t   acc_y           = 0;
static int16_t   acc_spread      = 0;
static int16_t   scroll_h        = 0;
static int16_t   scroll_v        = 0;
static bool      pinch_ctrl_held = false;

static void scroll_add(report_mouse_t *report, int16_t dx, int16_t dy) {
    scroll_h += dx;
    scroll_v += dy;
    int16_t h = scroll_h / NOCKTURNE_SCROLL_DIVISOR;
    int16_t v = scroll_v / NOCKTURNE_SCROLL_DIVISOR;
    scroll_h -= h * NOCKTURNE_SCROLL_DIVISOR;
    scroll_v -= v * NOCKTURNE_SCROLL_DIVISOR;
#ifdef NOCKTURNE_SCROLL_INVERT
    report->h += h;
    report->v -= v;
#else
    report->h -= h;
    report->v += v;
#endif
}

/* NOCKTURNE_ZOOM_IN_MAC / NOCKTURNE_ZOOM_OUT_MAC on macOS and iOS, Ctrl + wheel elsewhere. */
static void pinch_zoom(report_mouse_t *report, bool zoom_in) {
    os_variant_t os = detected_host_os();
    if (os == OS_MACOS || os == OS_IOS) {
        tap_code16(zoom_in ? NOCKTURNE_ZOOM_IN_MAC : NOCKTURNE_ZOOM_OUT_MAC);
        return;
    }
    if (!pinch_ctrl_held) {
        // Weak mods do not disturb a Ctrl the user is holding.
        add_weak_mods(MOD_BIT(KC_LCTL));
        send_keyboard_report();
        pinch_ctrl_held = true;
    }
    report->v += zoom_in ? 1 : -1;
}

static void pinch_release(void) {
    if (pinch_ctrl_held) {
        del_weak_mods(MOD_BIT(KC_LCTL));
        send_keyboard_report();
        pinch_ctrl_held = false;
    }
}

static void two_finger(report_mouse_t *left, report_mouse_t *right) {
    int16_t sum_x  = left->x + right->x;
    int16_t sum_y  = left->y + right->y;
    int16_t spread = right->x - left->x; // > 0: fingers move apart

    left->x = left->y = right->x = right->y = 0;

    if (gesture == GESTURE_NONE) {
        gesture = GESTURE_UNDECIDED;
        acc_x = acc_y = acc_spread = 0;
        scroll_h = scroll_v = 0;
    }

    switch (gesture) {
        case GESTURE_UNDECIDED:
            acc_x += sum_x;
            acc_y += sum_y;
            acc_spread += spread;
            // One finger resting and the other moving sideways counts as a pinch.
            if (abs(acc_spread) >= NOCKTURNE_GESTURE_THRESHOLD && abs(acc_spread) >= abs(acc_x) && abs(acc_spread) > abs(acc_y)) {
                gesture    = GESTURE_PINCH;
                acc_spread = 0;
            } else if (MAX(abs(acc_x), abs(acc_y)) >= NOCKTURNE_GESTURE_THRESHOLD * 2) {
                gesture = GESTURE_SCROLL;
            }
            break;
        case GESTURE_SCROLL:
            scroll_add(left, sum_x, sum_y);
            break;
        case GESTURE_PINCH:
            acc_spread += spread;
            while (acc_spread >= NOCKTURNE_PINCH_STEP) {
                pinch_zoom(left, true);
                acc_spread -= NOCKTURNE_PINCH_STEP;
            }
            while (acc_spread <= -NOCKTURNE_PINCH_STEP) {
                pinch_zoom(left, false);
                acc_spread += NOCKTURNE_PINCH_STEP;
            }
            break;
        default:
            break;
    }
}

/*
 * After a two-finger gesture the pads are ignored until both are released:
 * the finger lifted last does not move the cursor, and the taps the pads
 * report on release become one middle click (two-finger tap) or nothing.
 */
static void settle(report_mouse_t *left, report_mouse_t *right, bool any_touched) {
    if (any_touched) {
        settle_time = timer_read();
    } else if (timer_elapsed(settle_time) >= NOCKTURNE_GESTURE_COOLDOWN_MS) {
        settling = false;
        return;
    }

    bool tapped = (left->buttons | right->buttons) & MOUSE_BTN1;
    left->x = left->y = right->x = right->y = 0;
    left->buttons &= ~MOUSE_BTN1;
    right->buttons &= ~MOUSE_BTN1;
    if (tapped && last_gesture == GESTURE_UNDECIDED) {
        left->buttons |= MOUSE_BTN3;
        last_gesture = GESTURE_NONE; // one click even if both pads report the tap
    }
}

/* ------------------------------------------------------- tap and drag */

typedef enum {
    TAP_IDLE,
    TAP_PENDING, // tapped, waiting for the next touch
    TAP_SECOND,  // touched again after a tap: drag or double click
    TAP_DRAG,    // left button held until the finger is lifted
    TAP_LIFTED,  // finger lifted during a drag, button still held
    TAP_DOUBLE,  // button up between the two clicks of a double click
    TAP_DOUBLE2, // second click of a double click
} tap_state_t;

typedef struct {
    tap_state_t state;
    bool        was_touched;
    bool        ignore_tap; // the pad's tap for a touch already handled here
    uint16_t    time;
    uint8_t     moved;
    int16_t     rest_x; // cursor speed remainders
    int16_t     rest_y;
} tap_drag_t;

static tap_drag_t tap_left;
static tap_drag_t tap_right;

/*
 * Tap: click after NOCKTURNE_TAP_DRAG_TERM. Tap, then touch again and move
 * (or hold): left drag until the finger is lifted and does not come back
 * within NOCKTURNE_DRAG_RELEASE_TERM. Tap twice: double click.
 * The pad's own tap becomes the click only here, so a lone tap is delayed.
 */
static void tap_drag(tap_drag_t *t, report_mouse_t *report, bool touched) {
    bool tapped    = report->buttons & MOUSE_BTN1;
    bool new_touch = touched && !t->was_touched;
    t->was_touched = touched;
    report->buttons &= ~MOUSE_BTN1;
    if (new_touch) {
        t->ignore_tap = false;
    }

    switch (t->state) {
        case TAP_IDLE:
            if (tapped && !t->ignore_tap) {
                t->state = TAP_PENDING;
                t->time  = timer_read();
            }
            break;
        case TAP_PENDING:
            if (new_touch) {
                t->state = TAP_SECOND;
                t->time  = timer_read();
                t->moved = 0;
            } else if (timer_elapsed(t->time) >= NOCKTURNE_TAP_DRAG_TERM) {
                report->buttons |= MOUSE_BTN1;
                t->state = TAP_IDLE;
            }
            break;
        case TAP_SECOND:
            report->buttons &= ~MOUSE_BTN2; // no right click from a hold that starts a drag
            if (!touched) {
                report->buttons |= MOUSE_BTN1; // first click of the double click
                t->state      = TAP_DOUBLE;
                t->ignore_tap = true;
                break;
            }
            t->moved = qadd8(t->moved, abs(report->x) + abs(report->y));
            if (t->moved >= NOCKTURNE_TAP_DRAG_MOVE || timer_elapsed(t->time) >= NOCKTURNE_TAP_DRAG_TERM) {
                report->buttons |= MOUSE_BTN1;
                t->state = TAP_DRAG;
            }
            break;
        case TAP_DRAG:
            report->buttons &= ~MOUSE_BTN2;
            report->buttons |= MOUSE_BTN1;
            if (!touched) {
                t->state = TAP_LIFTED;
                t->time  = timer_read();
            }
            break;
        case TAP_LIFTED:
            report->buttons &= ~MOUSE_BTN2;
            if (touched) {
                report->buttons |= MOUSE_BTN1;
                t->state = TAP_DRAG;
            } else if (timer_elapsed(t->time) < NOCKTURNE_DRAG_RELEASE_TERM) {
                report->buttons |= MOUSE_BTN1;
            } else {
                t->state      = TAP_IDLE;
                t->ignore_tap = true;
            }
            break;
        case TAP_DOUBLE:
            t->state = TAP_DOUBLE2;
            break;
        case TAP_DOUBLE2:
            report->buttons |= MOUSE_BTN1;
            t->state = TAP_IDLE;
            break;
    }
}

static mouse_xy_report_t cursor_scale(int16_t delta, int16_t *rest) {
    int16_t scaled = delta * NOCKTURNE_CURSOR_MULTIPLIER + *rest;
    int16_t out    = scaled / NOCKTURNE_CURSOR_DIVISOR;
    *rest          = scaled - out * NOCKTURNE_CURSOR_DIVISOR;
    return CONSTRAIN_HID_XY(out);
}

static void cursor_speed(tap_drag_t *t, report_mouse_t *report) {
    report->x = cursor_scale(report->x, &t->rest_x);
    report->y = cursor_scale(report->y, &t->rest_y);
}

static void tap_drag_reset(void) {
    tap_left.state  = TAP_IDLE;
    tap_right.state = TAP_IDLE;
}

report_mouse_t pointing_device_task_combined_kb(report_mouse_t left, report_mouse_t right) {
    bool left_touched  = left.buttons & MTCH6102_TOUCH_FLAG;
    bool right_touched = right.buttons & MTCH6102_TOUCH_FLAG;
    left.buttons &= ~MTCH6102_TOUCH_FLAG;
    right.buttons &= ~MTCH6102_TOUCH_FLAG;

    if (left_touched && right_touched) {
        settling = false;
        two_finger(&left, &right);
    } else {
        if (gesture != GESTURE_NONE) {
            last_gesture = gesture;
            gesture      = GESTURE_NONE;
            settling     = true;
            settle_time  = timer_read();
            pinch_release();
            scroll_h = scroll_v = 0;
        }
        if (settling) {
            settle(&left, &right, left_touched || right_touched);
        }
    }

    // Two-finger gestures own the taps; single fingers go through tap and drag.
    if (gesture != GESTURE_NONE || settling) {
        tap_drag_reset();
        tap_left.was_touched  = left_touched;
        tap_right.was_touched = right_touched;
    } else {
        tap_drag(&tap_left, &left, left_touched);
        tap_drag(&tap_right, &right, right_touched);
        cursor_speed(&tap_left, &left);
        cursor_speed(&tap_right, &right);
    }

    return pointing_device_task_combined_user(left, right);
}
