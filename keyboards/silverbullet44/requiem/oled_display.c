/* Copyright 2023 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include QMK_KEYBOARD_H

enum layer {
    _QWERTY,
    _CURSOR,
    _CALC,
    _ADJUST,
};

#ifdef OLED_ENABLE
#include <stdio.h>
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_180;
}

static void render_makai_logo(void) {
    static const char PROGMEM makai_logo[] = {
        0,  0,  0,224,224,160,160,224,224,176,176, 48,160,160,224,224,160,160,  0,  0,  0,  0,224,224, 32, 32, 32,224,224, 32, 32, 32,224,224,  0,  0,  0,  0,128,240,112, 32, 96, 64, 32,224,224,  0,160,240,240,160,224,192,  0,  0,  0,224,224,176,176,224,224,  0,  0,224, 32, 32,224,224,128,192,  0,  0, 96,176,160,240,240,240,160,160,  0,  0,224,224,  0,240,240,  0,  0,  0,  0,  0,128,224,240, 32,  0,192,240,240,176,128,128,128,128,128,  0,  0, 32, 32, 32, 32, 32, 32, 32,  0,192,192,192, 96, 32, 48, 48, 32,  0,  0,
        0,  0,  0,255,255,  4,250,255,175,170,252,248,252,170,175,255,250,  4,  0,  0,  0, 64, 79, 47, 57,249,217, 15, 15, 25,249,249,111,111,192,128,  0,  0,131, 36,254,255,177,  0,  7,255,252, 12,166,255,255,166,167,  3,  0,  0, 38, 63,159,134,134,191,191,128,129,165,152,136,157,191, 55, 49,  0,  0, 64, 94, 70,223,223,223,230,126, 96,192, 67, 75, 88,255, 63,  0,  0,  8, 12,255,255,255,  0, 12,  7,  3,  1,255,255,255,136,136,136,  0,  0,  0,255,255,127, 17, 17, 63, 63,128,255,255, 31,  6,254,254,254,  6,  0,  0,
        0,  8, 14,  7,  1,  8, 12,  6,  3,  1,  0, 15, 15, 12, 15, 14, 15, 14, 12,  0,  0,  0,  8, 12,  7,  3,  0,  0,  0,  0, 15, 15,  0,  0,  0,  0,  0,  0, 12, 13,  7,  7,  2,  8,  6,  3,  6, 14, 12, 13, 13, 12, 12, 12,  0,  0,  8,  8, 15, 15,  8, 15, 15,  8, 15, 15,  8,  8, 15, 15,  8,  8,  0,  0,  0,  5, 13, 13, 15,  7,  4,  4,  0,  1,  3,  6, 15, 12,  8,  0,  0,  0,  0, 15, 15, 15,  0,  0,  0,  0,  0, 15, 15, 15,  0,  0,  0,  0,  0,  8, 15,  3,  0,  0,  0,  0, 12,  7,  3,  0,  0,  0, 15, 15, 15,  0,  0,  0,
    };
    oled_write_raw_P(makai_logo, sizeof(makai_logo));
}

static void render_mod_stat(void) {
    uint8_t modifiers = get_mods();
    led_t led_state = host_keyboard_led_state();
    oled_write("  ", false);
    oled_write("CapsLock", led_state.caps_lock);
    oled_write("  ", false);
    oled_write_ln("NumLock", led_state.num_lock);
    oled_write("  ", false);
    oled_write("Ctrl", (modifiers & MOD_MASK_CTRL));
    oled_write(" ", false);
    oled_write("Shift", (modifiers & MOD_MASK_SHIFT));
    oled_write(" ", false);
    oled_write("Alt", (modifiers & MOD_MASK_ALT));
    oled_write(" ", false);
    oled_write("OS", (modifiers & MOD_MASK_GUI));
}

// static char* led_mode_name(uint8_t led_mode) {
//     char buf[12];
//     snprintf(buf, 12, "%d", led_mode);
//     return buf*;
// }

extern rgblight_config_t rgblight_config;
rgblight_config_t rgblight_config_bak;
void render_led_stat(void) {
  static char led_buf[24] = "LED state ready.\n";
  if (rgblight_config_bak.enable != rgblight_config.enable ||
      rgblight_config_bak.mode != rgblight_config.mode ||
      rgblight_config_bak.hue != rgblight_config.hue ||
      rgblight_config_bak.sat != rgblight_config.sat ||
      rgblight_config_bak.val != rgblight_config.val
  ) {
    snprintf(led_buf, sizeof(led_buf) - 1, "  H:%3d S:%3d V:%3d\n",
      rgblight_config.hue,
      rgblight_config.sat,
      rgblight_config.val);
    rgblight_config_bak = rgblight_config;
  }

  oled_write("  LEDMode: ", false);
  static char led_modes[20][12] = {
    "Static",
    "Breath1", "Breath2", "Breath3", "Breath4",
    "Mood1",   "Mood2",   "Mood3",
    "Swirl1",  "Swirl2",  "Swirl3",  "Swirl4", "Swirl5", "Swirl6",
    "Snake1",  "Snake2",  "Snake3",  "Snake4", "Snake5", "Snake6"
};
  oled_write(led_modes[rgblight_config.mode-1], false);
  oled_write("\n", false);
  oled_write(led_buf, false);
}

static void render_status(void) {
    oled_write(" SilverBulletRequiem\n\n", false);

    oled_write("    ", false);
    layer_state_t layer = get_highest_layer(layer_state);
    switch (layer) {
        case _QWERTY:
            oled_write("QWERTY", false);
            break;
        case _CURSOR:
            oled_write("Cursor", false);
            break;
        case _CALC:
            oled_write("Number", false);
            break;
        case _ADJUST:
            oled_write("Adjust", false);
            break;
        default:
            oled_write("Undefined", false);
    }
    oled_write(" Layer\n", false);
    if (layer == _ADJUST) {
        render_led_stat();
    } else {
        render_mod_stat();
    }
}

static void render_logo(void) {
    static const char PROGMEM logo[] = {
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  4,124,224,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,128,192, 96, 48, 24, 24, 12, 12,  6,  7, 62,242,131,  3,  3,  3,  3,  3,  3,  6,  6,  6,  4, 12, 24, 24, 48, 96,224,192,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,128,192,224,224,240,240,240,240,240,240,240,240, 48,  0,  0,  0,  0,  0,  0,  0,  0,  0,192,224, 48,152,248, 48,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,192,248, 30,  7,  3,  0,  0,  0,  0,128,224, 48, 24,  8,  4,  5, 31,250,130,  2,  2,  2,  6,  4, 12,  8, 16, 96,192,  0,  0,  0,128,129,135,142,248,224, 64, 96, 96, 32, 32, 48, 16, 16,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0, 15, 31, 63, 59,113,225,225,193,129,  3,  3,  3,129,224,240, 54,  2,  0,  0,224,248,254,255, 55, 13,  6,  1,  0,  0,240,252,248,  0,  0,128,224,224,128,  0,128,240,248,252,252,216,248, 48,  0,  0,  0,248,252,252,188,224, 48,248,240,128,  0,  0,  0,255,129,  0,  0,128,128,128,192,220,255, 64, 96, 32, 32, 48, 48, 16, 17, 31,252,200, 12, 12,  4,  4,  6,  2,  2,195,127,  1,  1,  1,  1,  0,  0,  0,255,127,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0, 48,124,126,115,112,112,112,121, 63, 31,  6,  0,  0, 15, 31, 31, 24,  8, 12,  7, 63, 63,127,127, 96, 48, 48, 24,  4, 15, 31, 31, 31, 28,  6,  3,  0,  0,  1,  1,  3, 15, 15, 28, 24, 25,  8, 12,  4,  6, 15, 31, 31, 15,  3,  0, 12,  4,  4,  6,  6,  2,  2,  3, 15, 61,113,193,128,  0,  0,  0,  0,  3,  4,  8, 16, 16, 32, 32, 32, 96, 96, 39,126,224, 48, 16,  8, 12,  6,  1,  0,  0,  0,  0,128,224,120, 31,  7,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,192,224,224,224,224,224,240,240,224,224,224,224,224,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,128,192,240, 56,216,120, 16,  0,  0,  0,129,227,247, 62,220,120, 24, 48, 48, 96, 96, 96, 96, 64, 64, 64, 64, 96, 99,254,240,240,240, 48, 24, 12, 12,  6,  3,129,192,224,224,128,  0,  0,  0,  0,128,192,224,224,192,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,224,225,249,255,247,113,112,120,120,232,236,196,  3,  1,192,240,252,124, 14,  0,128,224,112,  0,  0,  0,224,248,254,255, 51, 12,  7,  1,  0,128,240,248,254,255, 27, 12,  3,  1,  0,128,240,248,252,252,220,248, 48,  0,  0,128,242,254,255,119, 31, 59,  1,  1,153,124,126,255,239,231,243,253,223,  0, 60,126,255,255,231,227,249,255,  6,  0,  0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,192,240,120,120,248,252,127,127,120,120, 56, 56, 56, 28, 28, 12, 15,  7,  0,  0,  3,  3,  3,  3,  1, 15, 15, 15, 12, 12,  6,  3, 31, 63,127,127,112, 48, 24, 12,  6, 15, 31, 63,127,121, 48, 48, 24, 12,  6,  3,  7, 15, 15,  8,  8,  8, 12,  4,  2, 63,127,127,127, 96, 48, 16,  8,  6,  0,  0,  0, 28, 63, 63, 31,  1,  0,  0,  0,  0, 24, 62, 63, 63,  7,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    };
    oled_write_raw_P(logo, sizeof(logo));
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_makai_logo();
        oled_set_cursor(0, 3);
        render_status();
    } else {
        render_logo();
    }
    return true;
}
#endif
