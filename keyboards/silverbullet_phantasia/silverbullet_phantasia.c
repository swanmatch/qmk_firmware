/* Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "silverbullet_phantasia.h"
#include "mtch6102.h"
#include "transactions.h"
#include "lib/lib8tion/lib8tion.h"
#include <stdlib.h>

/* ---------------------------------------------------------------- settings */

#ifndef PHANTASIA_SCROLL_DIVISOR
#    define PHANTASIA_SCROLL_DIVISOR 8 // pad movement per wheel step
#endif
#ifndef PHANTASIA_PINCH_STEP
#    define PHANTASIA_PINCH_STEP 32 // change of finger distance per zoom step
#endif
#ifndef PHANTASIA_GESTURE_THRESHOLD
#    define PHANTASIA_GESTURE_THRESHOLD 8 // movement before a two-finger gesture is decided
#endif
#ifndef PHANTASIA_GESTURE_COOLDOWN_MS
#    define PHANTASIA_GESTURE_COOLDOWN_MS 150 // pads stay ignored this long after both are released from a gesture
#endif
#ifndef PHANTASIA_REST_HUE_STEP
#    define PHANTASIA_REST_HUE_STEP 16
#endif
#ifndef PHANTASIA_REST_VAL_STEP
#    define PHANTASIA_REST_VAL_STEP 32
#endif
/* Scrolling follows the finger like a touchpad; define this for wheel-style direction. */
// #define PHANTASIA_SCROLL_INVERT

typedef union {
    uint32_t raw;
    struct {
        bool    keys_off : 1;
        bool    rest_off : 1;
        uint8_t rest_mode : 3;
        uint8_t pinch_style : 2;
        bool    left_scroll : 1;
        bool    right_scroll : 1;
        uint8_t rest_hue : 8;
        uint8_t rest_val : 8; // fraction of RGB_MATRIX_MAXIMUM_BRIGHTNESS
    };
} phantasia_config_t;

_Static_assert(sizeof(phantasia_config_t) == sizeof(uint32_t), "phantasia_config_t must fit in eeconfig_kb");

static phantasia_config_t config;

static void config_save(void) {
    eeconfig_update_kb(config.raw);
}

void eeconfig_init_kb(void) {
    config.raw         = 0;
    config.rest_mode   = REST_BREATH;
    config.pinch_style = PINCH_AUTO;
    config.rest_hue    = 180;
    config.rest_val    = 255;
    config_save();
    eeconfig_init_user();
}

/* ------------------------------------------------- master -> slave sync */

static void sync_slave_handler(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
    if (in_len == sizeof(config)) {
        memcpy(&config, in_data, sizeof(config));
    }
}

static void sync_config(void) {
    static uint32_t last_sent = 0;
    static uint32_t last_time = 0;

    if (config.raw != last_sent || timer_elapsed32(last_time) > 1000) {
        if (transaction_rpc_send(PHANTASIA_SYNC, sizeof(config), &config)) {
            last_sent = config.raw;
            last_time = timer_read32();
        }
    }
}

/* ------------------------------------------------------- touch gestures */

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
static bool      drag_scroll     = false;
static bool      pinch_ctrl_held = false;

static void scroll_reset(void) {
    scroll_h = 0;
    scroll_v = 0;
}

void phantasia_set_drag_scroll(bool enable) {
    if (drag_scroll != enable) {
        drag_scroll = enable;
        scroll_reset();
    }
}

static void scroll_add(report_mouse_t *report, int16_t dx, int16_t dy, int16_t divisor) {
    scroll_h += dx;
    scroll_v += dy;
    int16_t h = scroll_h / divisor;
    int16_t v = scroll_v / divisor;
    scroll_h -= h * divisor;
    scroll_v -= v * divisor;
#ifdef PHANTASIA_SCROLL_INVERT
    report->h += h;
    report->v -= v;
#else
    report->h -= h;
    report->v += v;
#endif
}

static bool pinch_uses_gui_keys(void) {
    switch (config.pinch_style) {
        case PINCH_CTRL_WHEEL:
            return false;
        case PINCH_GUI_KEYS:
            return true;
        default: {
            os_variant_t os = detected_host_os();
            return os == OS_MACOS || os == OS_IOS;
        }
    }
}

static void pinch_zoom(report_mouse_t *report, bool zoom_in) {
    if (pinch_uses_gui_keys()) {
        tap_code16(zoom_in ? LGUI(KC_EQL) : LGUI(KC_MINS));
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
    // Both reports are already in screen orientation (the left pad's Y is turned over by POINTING_DEVICE_INVERT_Y).
    int16_t sum_x  = left->x + right->x;
    int16_t sum_y  = left->y + right->y;
    int16_t spread = right->x - left->x; // > 0: fingers move apart

    left->x = left->y = right->x = right->y = 0;

    if (gesture == GESTURE_NONE) {
        gesture = GESTURE_UNDECIDED;
        acc_x = acc_y = acc_spread = 0;
        scroll_reset();
    }

    switch (gesture) {
        case GESTURE_UNDECIDED:
            acc_x += sum_x;
            acc_y += sum_y;
            acc_spread += spread;
            // One finger resting and the other moving sideways counts as a pinch.
            if (abs(acc_spread) >= PHANTASIA_GESTURE_THRESHOLD && abs(acc_spread) >= abs(acc_x) && abs(acc_spread) > abs(acc_y)) {
                gesture    = GESTURE_PINCH;
                acc_spread = 0;
            } else if (MAX(abs(acc_x), abs(acc_y)) >= PHANTASIA_GESTURE_THRESHOLD * 2) {
                gesture = GESTURE_SCROLL;
            }
            break;
        case GESTURE_SCROLL:
            scroll_add(left, sum_x, sum_y, PHANTASIA_SCROLL_DIVISOR * 2);
            break;
        case GESTURE_PINCH:
            acc_spread += spread;
            while (acc_spread >= PHANTASIA_PINCH_STEP) {
                pinch_zoom(left, true);
                acc_spread -= PHANTASIA_PINCH_STEP;
            }
            while (acc_spread <= -PHANTASIA_PINCH_STEP) {
                pinch_zoom(left, false);
                acc_spread += PHANTASIA_PINCH_STEP;
            }
            break;
        default:
            break;
    }
}

static void one_finger(report_mouse_t *report, bool scroll) {
    if (!scroll) {
        return;
    }
    scroll_add(report, report->x, report->y, PHANTASIA_SCROLL_DIVISOR);
    report->x = 0;
    report->y = 0;
}

/*
 * After a two-finger gesture the pads are ignored until both are released:
 * the finger lifted last does not move the cursor, and the taps the pads
 * report on release become one right click (two-finger tap) or nothing.
 */
static void settle(report_mouse_t *left, report_mouse_t *right, bool any_touched) {
    if (any_touched) {
        settle_time = timer_read();
    } else if (timer_elapsed(settle_time) >= PHANTASIA_GESTURE_COOLDOWN_MS) {
        settling = false;
        return;
    }

    bool tapped = (left->buttons | right->buttons) & MOUSE_BTN1;
    left->x = left->y = right->x = right->y = 0;
    left->buttons &= ~MOUSE_BTN1;
    right->buttons &= ~MOUSE_BTN1;
    if (tapped && last_gesture == GESTURE_UNDECIDED) {
        left->buttons |= MOUSE_BTN2;
        last_gesture = GESTURE_NONE; // one click even if both pads report the tap
    }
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
            scroll_reset();
        }
        if (settling) {
            settle(&left, &right, left_touched || right_touched);
        }
        if (!settling) {
            one_finger(&left, drag_scroll || config.left_scroll);
            one_finger(&right, drag_scroll || config.right_scroll);
        }
    }

    return pointing_device_task_combined_user(left, right);
}

/* ---------------------------------------------------------- LED zones */

static uint8_t touch_glow = 0; // the pad on this half

static void touch_glow_task(void) {
    static uint16_t last = 0;
    if (timer_elapsed(last) < 10) {
        return;
    }
    last       = timer_read();
    touch_glow = mtch6102_is_touched() ? qadd8(touch_glow, 48) : qsub8(touch_glow, 6);
}

static rgb_t rest_color(uint8_t index) {
    uint8_t val  = scale8(config.rest_val, RGB_MATRIX_MAXIMUM_BRIGHTNESS);
    uint8_t time = scale16by8(g_rgb_timer, qadd8(rgb_matrix_get_speed() / 4, 1));
    hsv_t   hsv  = {config.rest_hue, 255, val};

    switch (config.rest_mode) {
        case REST_BREATH:
            hsv.v = scale8(abs8(sin8(time / 2) - 128) * 2, val);
            break;
        case REST_RAINBOW:
            hsv.h = g_led_config.point[index].x + g_led_config.point[index].y - time;
            break;
        case REST_TOUCH:
            hsv.v = scale8(touch_glow, val);
            break;
        default:
            break;
    }
    return hsv_to_rgb(hsv);
}

bool rgb_matrix_indicators_advanced_kb(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        if (HAS_FLAGS(g_led_config.flags[i], LED_FLAG_UNDERGLOW)) {
            if (config.rest_off) {
                rgb_matrix_set_color(i, 0, 0, 0);
            } else if (config.rest_mode != REST_FOLLOW) {
                rgb_t rgb = rest_color(i);
                rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
            }
        } else if (config.keys_off) {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    return rgb_matrix_indicators_advanced_user(led_min, led_max);
}

/* ------------------------------------------------------------- keycodes */

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_user(keycode, record)) {
        return false;
    }

    if (keycode == PH_DRAG) {
        phantasia_set_drag_scroll(record->event.pressed);
        return false;
    }
    if (keycode < PH_KTOG || keycode > PH_PNCH) {
        return true;
    }
    if (!record->event.pressed) {
        return false;
    }

    switch (keycode) {
        case PH_KTOG:
            config.keys_off = !config.keys_off;
            break;
        case PH_RTOG:
            config.rest_off = !config.rest_off;
            break;
        case PH_RMOD:
            if (get_mods() & MOD_MASK_SHIFT) {
                config.rest_mode = (config.rest_mode + REST_MODE_COUNT - 1) % REST_MODE_COUNT;
            } else {
                config.rest_mode = (config.rest_mode + 1) % REST_MODE_COUNT;
            }
            config.rest_off = false;
            break;
        case PH_RHUI:
            config.rest_hue += PHANTASIA_REST_HUE_STEP;
            break;
        case PH_RHUD:
            config.rest_hue -= PHANTASIA_REST_HUE_STEP;
            break;
        case PH_RVAI:
            config.rest_val = qadd8(config.rest_val, PHANTASIA_REST_VAL_STEP);
            break;
        case PH_RVAD:
            config.rest_val = qsub8(config.rest_val, PHANTASIA_REST_VAL_STEP);
            break;
        case PH_LSCR:
            config.left_scroll = !config.left_scroll;
            scroll_reset();
            break;
        case PH_RSCR:
            config.right_scroll = !config.right_scroll;
            scroll_reset();
            break;
        case PH_PNCH:
            config.pinch_style = (config.pinch_style + 1) % PINCH_STYLE_COUNT;
            break;
    }
    config_save();
    return false;
}

/* ------------------------------------------------------------ lifecycle */

void keyboard_post_init_kb(void) {
    config.raw = eeconfig_read_kb();
    transaction_register_rpc(PHANTASIA_SYNC, sync_slave_handler);
    keyboard_post_init_user();
}

void housekeeping_task_kb(void) {
    if (is_keyboard_master()) {
        sync_config();
    }
    touch_glow_task();
    housekeeping_task_user();
}
