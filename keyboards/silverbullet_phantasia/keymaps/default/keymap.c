/* Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include QMK_KEYBOARD_H

enum layer {
    _QWERTY,
    _CURSOR,
    _CALC,
    _ADJUST,
};

enum custom_keycodes {
    KC_00 = SAFE_RANGE,
    ALTAB,
    SALTAB,
};

#define CALC     LT(_CALC,   KC_ESC)
#define CRSR     LT(_CURSOR, KC_TAB)
#define ALT_F5   LALT_T(KC_F5)
#define SFT_SPC  LSFT_T(KC_SPC)
#define CTRL_ENT LCTL_T(KC_ENT)
#define GUI_F12  GUI_T(KC_F12)
#define ALT_BSPC LALT_T(KC_BSPC)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* QWERTY
 * ,-----------------------------------------.                                  ,-----------------------------------------.
 * | Tab  |   Q  |   W  |   E  |   R  |   T  |                                  |   Y  |   U  |   I  |   O  |   P  |  =   |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |Shift |   A  |   S  |   D  |   F  |   G  |                                  |   H  |   J  |   K  |   L  |   ;  |  '   |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * | Ctrl |   Z  |   X  |   C  |   V  |   B  |-------.-------.  ,---------------|   N  |   M  |   ,  |   .  |   /  |  -   |
 * `-----------------------------------------/       /       /   \       \      \----------------------------------------'
 *                          | Alt  | Alt  | / Shift / Calc  /     \ Cursor\ Ctrl | Del  |  App  |
 *                          |  F5  | Bksp |/ Space /  Esc  /       \  Tab  \ Enter\     |  F12  |
 *                          `-----------------------------'         '---------------------------'
 */
  [_QWERTY] = LAYOUT(
    KC_TAB,   KC_Q, KC_W, KC_E, KC_R, KC_T,                KC_Y, KC_U, KC_I,    KC_O,   KC_P,    KC_EQL,
    KC_LSFT,  KC_A, KC_S, KC_D, KC_F, KC_G,                KC_H, KC_J, KC_K,    KC_L,   KC_SCLN, KC_QUOT,
    KC_LCTL,  KC_Z, KC_X, KC_C, KC_V, KC_B,                KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_MINS,
                 ALT_F5, ALT_BSPC, SFT_SPC, CALC,    CRSR, CTRL_ENT, KC_DEL, GUI_F12
  ),

/* Cursor (both touch pads scroll while this layer is on)
 * ,-----------------------------------------.                                  ,-----------------------------------------.
 * |      |  F1  |  F2  | PgUp |  F4  |  F5  |                                  |  F6  |  F7  |  Up  |  F9  | F10  |Reset |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |      |  ~   | Home | PgDw | End  |  (   |                                  |  )   | Left | Down |Right |  |   | F11  |
 * |------+------+------+------+------+------+                                  +------+------+------+------+------+------|
 * |      |  `   | CLft |  F3  | CRgt |SALTAB|-------.-------.  ,---------------|ALTTAB| OSL  |  F8  | OSR  |  \   |      |
 * `-----------------------------------------/       /       /   \       \      \----------------------------------------'
 *                          | Btn2 | Btn1 | / IME   /Adjust /     \       \      \  |      |      |
 *                          |      |      |/       /       /       \       \      \ |      |      |
 *                          `-----------------------------'         '-----------------------------'
 */
  [_CURSOR] = LAYOUT(
    _______, KC_F1,   KC_F2,      KC_PGUP, KC_F4,      KC_F5,                              KC_F6,   KC_F7,        KC_UP,   KC_F9,        KC_F10,  QK_RBT,
    _______, KC_TILD, KC_HOME,    KC_PGDN, KC_END,     KC_LPRN,                            KC_RPRN, KC_LEFT,      KC_DOWN, KC_RGHT,      KC_PIPE, KC_F11,
    _______, KC_GRV,  C(KC_LEFT), KC_F3,   C(KC_RGHT), S(ALTAB),                           ALTAB,   LCA(KC_LEFT), KC_F8,   LCA(KC_RGHT), KC_BSLS, XXXXXXX,
                                  MS_BTN2,    MS_BTN1, C(KC_SPC), MO(_ADJUST),    _______, _______, _______, _______
  ),

/* Calculator
 * ,-----------------------------------------.                                  ,-----------------------------------------.
 * |Reset |  1   |  2   |  3   |  4   |  5   |                                  |  6   |  7   |  8   |  9   |  0   |      |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |      |  @   |  #   |  $   |  %   |  [   |                                  |  ]   |  4   |  5   |  6   |  +   |      |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |      |  ^   |  &   |  *   |  !   |  {   |-------.-------.  ,---------------|  }   |  1   |  2   |  3   |  =   |      |
 * `-----------------------------------------/       /       /   \       \       \----------------------------------------'
 *                          |      |      | /       /       /     \Adjust \       \  |      |      |
 *                          |      |      |/       /       /       \       \   0   \ |  00  |  .   |
 *                          `-----------------------------'         '------------------------------'
 */
  [_CALC] = LAYOUT(
    QK_RBT,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                             KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
    _______, KC_AT,   KC_HASH, KC_DLR,  KC_PERC, KC_LBRC,                          KC_RBRC, KC_4,    KC_5,    KC_6,    KC_PPLS, _______,
    _______, KC_CIRC, KC_AMPR, KC_ASTR, KC_EXLM, KC_LCBR,                          KC_RCBR, KC_1,    KC_2,    KC_3,    KC_PEQL, _______,
                               _______, _______, _______, _______,    MO(_ADJUST), KC_0,    KC_00,   KC_PDOT
  ),

/* Adjust
 * Left: palm rest LEDs and touch pads.  Right: key LEDs (RGB Matrix).
 * ,-----------------------------------------.                                  ,-----------------------------------------.
 * | Boot |KeyTog|RstTog|RstMod|      |      |                                  |RMTog | MOD+ | HUE+ | SAT+ | VAL+ |      |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |      |      |RHue+ |RVal+ |LScrl |Pinch |                                  | SPD+ | MOD- | HUE- | SAT- | VAL- |      |
 * |------+------+------+------+------+------|                                  |------+------+------+------+------+------|
 * |      |      |RHue- |RVal- |RScrl |      |-------.-------.  ,---------------| SPD- |      |      |      |      |EEClr |
 * `-----------------------------------------/       /       /   \       \       \----------------------------------------'
 */
  [_ADJUST] = LAYOUT(
    QK_BOOT, PH_KTOG, PH_RTOG, PH_RMOD, XXXXXXX, XXXXXXX,                      RM_TOGG, RM_NEXT, RM_HUEU, RM_SATU, RM_VALU, XXXXXXX,
    XXXXXXX, XXXXXXX, PH_RHUI, PH_RVAI, PH_LSCR, PH_PNCH,                      RM_SPDU, RM_PREV, RM_HUED, RM_SATD, RM_VALD, XXXXXXX,
    XXXXXXX, XXXXXXX, PH_RHUD, PH_RVAD, PH_RSCR, XXXXXXX,                      RM_SPDD, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, EE_CLR,
                               XXXXXXX, XXXXXXX, XXXXXXX, _______,    _______, XXXXXXX, XXXXXXX, XXXXXXX
  )
};

layer_state_t layer_state_set_user(layer_state_t state) {
    phantasia_set_drag_scroll(layer_state_cmp(state, _CURSOR));
    return state;
}

static bool alt_pressed = false;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case KC_SCLN:
            // ; and : are swapped
            if (get_mods() & MOD_BIT(KC_LSFT)) {
                if (record->event.pressed) {
                    unregister_code(KC_LSFT);
                    tap_code(keycode);
                    register_code(KC_LSFT);
                }
            } else if (record->event.pressed) {
                tap_code16(S(keycode));
            }
            return false;
        case KC_00:
            if (record->event.pressed) {
                tap_code(KC_0);
                register_code(KC_0);
            } else {
                unregister_code(KC_0);
            }
            return false;
        case SALTAB:
        case ALTAB:
            if (record->event.pressed) {
                if (!alt_pressed) {
                    alt_pressed = true;
                    register_code(KC_LALT);
                }
                if (keycode == SALTAB) {
                    register_code(KC_LSFT);
                }
                register_code(KC_TAB);
            } else {
                unregister_code(KC_TAB);
                if (keycode == SALTAB) {
                    unregister_code(KC_LSFT);
                }
            }
            return false;
        default:
            // Any other key ends Alt+Tab and is swallowed.
            if (alt_pressed) {
                alt_pressed = false;
                unregister_code(KC_LALT);
                if (record->event.pressed) {
                    return false;
                }
            }
            break;
    }
    return true;
}
