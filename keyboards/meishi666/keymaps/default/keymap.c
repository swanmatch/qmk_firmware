// Copyright 2019 swanmatch
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layer_number {
    _CTL = 0,
    _CURSOL,
    _MOUSE
};

#define CTL    TO(_CTL)
#define CURSOL TO(_CURSOL)
#define MOUSE  TO(_MOUSE)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_CTL] = LAYOUT(
        C(KC_Z), CURSOL,  C(KC_Y),
                 C(KC_S),
        C(KC_C), UG_NEXT, C(KC_V)
    ),
    [_CURSOL] = LAYOUT(
        KC_ENT,  MOUSE,   KC_TAB,
                 KC_UP,
        KC_LEFT, KC_DOWN, KC_RGHT
    ),
    [_MOUSE] = LAYOUT(
        MS_BTN1, CTL,     MS_BTN2,
                 MS_UP,
        MS_LEFT, MS_DOWN, MS_RGHT
    )
};

#ifdef AUDIO_ENABLE
float tone_qwerty[][2] = SONG(QWERTY_SOUND);
float tone_dvorak[][2] = SONG(DVORAK_SOUND);
float music_scale[][2] = SONG(MUSIC_SCALE_SOUND);
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef AUDIO_ENABLE
    if (record->event.pressed) {
        switch (keycode) {
            case CTL:
                PLAY_SONG(tone_qwerty);
                break;
            case CURSOL:
                PLAY_SONG(tone_dvorak);
                break;
            case MOUSE:
                PLAY_SONG(music_scale);
                break;
        }
    }
#endif
    return true;
}

#ifdef AUDIO_ENABLE
void music_on_user(void) {
    music_scale_user();
}

void music_scale_user(void) {
    PLAY_SONG(music_scale);
}
#endif

#ifdef OLED_ENABLE
static void render_logo(void) {
    static const char PROGMEM logo[] = {
        0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94,
        0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0
    };
    oled_write_P(logo, false);
}

static void render_layer(void) {
    switch (get_highest_layer(layer_state)) {
        case _CTL:
            oled_write_ln_P(PSTR("Control Mode"), false);
            break;
        case _CURSOL:
            oled_write_ln_P(PSTR("Cursol Mode"), false);
            break;
        case _MOUSE:
            oled_write_ln_P(PSTR("Mouse Mode"), false);
            break;
        default:
            oled_write_ln_P(PSTR(""), false);
            break;
    }
}

#    ifdef RGBLIGHT_ENABLE
static void render_led_status(void) {
    char buf[24];
    snprintf(buf, sizeof(buf), "%c H%2d S%2d V%2d MODE%2d",
             rgblight_is_enabled() ? '*' : '.',
             (uint8_t)(rgblight_get_hue() / RGBLIGHT_HUE_STEP),
             (uint8_t)(rgblight_get_sat() / RGBLIGHT_SAT_STEP),
             (uint8_t)(rgblight_get_val() / RGBLIGHT_VAL_STEP),
             (uint8_t)rgblight_get_mode());
    oled_write(buf, false);
}
#    endif

bool oled_task_user(void) {
    render_logo();
    render_layer();
#    ifdef RGBLIGHT_ENABLE
    render_led_status();
#    endif
    return false;
}
#endif
