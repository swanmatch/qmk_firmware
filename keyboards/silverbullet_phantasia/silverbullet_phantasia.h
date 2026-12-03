/* Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include "quantum.h"

enum phantasia_keycodes {
    PH_KTOG = QK_KB_0, // key LEDs on/off
    PH_RTOG,           // palm rest LEDs on/off
    PH_RMOD,           // next palm rest mode (with Shift: previous)
    PH_RHUI,           // palm rest hue +
    PH_RHUD,           // palm rest hue -
    PH_RVAI,           // palm rest brightness +
    PH_RVAD,           // palm rest brightness -
    PH_LSCR,           // left pad: cursor <-> scroll
    PH_RSCR,           // right pad: cursor <-> scroll
    PH_DRAG,           // hold: both pads scroll
    PH_PNCH,           // pinch output: auto -> Ctrl+wheel -> GUI+=/-
};

typedef enum {
    REST_FOLLOW,  // same effect as the keys
    REST_SOLID,   // palm rest hue
    REST_BREATH,  // palm rest hue, breathing
    REST_RAINBOW, // moving rainbow
    REST_TOUCH,   // lights up while the pad on the same half is touched
    REST_MODE_COUNT,
} rest_mode_t;

typedef enum {
    PINCH_AUTO,       // GUI+=/- on macOS / iOS, Ctrl+wheel elsewhere
    PINCH_CTRL_WHEEL, // Ctrl + wheel (Windows, Linux, most apps)
    PINCH_GUI_KEYS,   // GUI + = / GUI + - (macOS browsers etc.)
    PINCH_STYLE_COUNT,
} pinch_style_t;

/* Make both pads scroll (e.g. while a layer is active). PH_DRAG uses the same switch. */
void phantasia_set_drag_scroll(bool enable);
