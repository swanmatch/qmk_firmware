// Copyright 2019 swanmatch
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Each layer gets a name for readability, which is then used in the keymap matrix below.
enum layer_number {
  _QWERTY = 0,
  _LOWER,
  _RAISE,
  _ADJUST
};

enum custom_keycodes {
  ADJUST = SAFE_RANGE,
  RM_RST,   // reset RGB matrix settings to default
  KC_00,
  RM_RIPL   // ripple effect (RGB matrix "multisplash")
};

#define CALC LT(_RAISE, KC_ESC)
#define CUSL LT(_LOWER, KC_TAB)
#define REVERSE(kc) \
case kc: \
  if (get_mods() & MOD_BIT(KC_LSFT)) { \
    if (record->event.pressed) { \
      unregister_code(KC_LSFT); \
      tap_code(kc); \
      register_code(KC_LSFT); \
    } \
  } else { \
    if (record->event.pressed) { \
      tap_code16(S(kc)); \
    } \
  } \
  return false; \
  break;

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  /* Qwerty
   * ,-----------------------------------------.             ,-----------------------------------------.
   * | Esc  |   1  |   2  |   3  |   4  |   5  |             |   6  |   7  |   8  |   9  |   0  |  \   |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * | Tab  |   Q  |   W  |   E  |   R  |   T  |             |   Y  |   U  |   I  |   O  |   P  |  =   |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * | Set  |   A  |   S  |   D  |   F  |   G  |             |   H  |   J  |   K  |   L  |   ;  |  '   |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * | Shift|   Z  |   X  |   C  |   V  |   B  |   [  |   ]  |   N  |   M  |   ,  |   .  |  /   |  -   |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * | Ctr  |  OS  | F12  | Alt  | Bksp |Space | Calc |Cursol|Enter | Del  |  Up  | Left | Down |Right |
   * `-------------------------------------------------------------------------------------------------'
   */
  [_QWERTY] = LAYOUT_5row(
    KC_ESC,  KC_1,    KC_2,   KC_3,          KC_4,    KC_5,                             KC_6,           KC_7,   KC_8,    KC_9,    KC_0,    KC_BSLS,
    KC_TAB,  KC_Q,    KC_W,   KC_E,          KC_R,    KC_T,                             KC_Y,           KC_U,   KC_I,    KC_O,    KC_P,    KC_EQL,
    ADJUST,  KC_A,    KC_S,   KC_D,          KC_F,    KC_G,                             KC_H,           KC_J,   KC_K,    KC_L,    KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z,    KC_X,   KC_C,          KC_V,    KC_B,           KC_LBRC, KC_RBRC, KC_N,           KC_M,   KC_COMM, KC_DOT,  KC_SLSH, KC_MINS,
    KC_LCTL, KC_LGUI, KC_F12, LALT_T(KC_F5), KC_BSPC, LSFT_T(KC_SPC), CALC,    CUSL,    LCTL_T(KC_ENT), KC_DEL, KC_APP,  KC_UP,  KC_DOWN, KC_RGHT
  ),
  /* Cursol
   * ,-----------------------------------------.             ,-----------------------------------------.
   * |      |      |      |      |      |      |             |      |      |      |      |      |      |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |  F1  |  F2  | PgUp |  F4  |  F5  |             |  F6  |  F7  |  Up  |  F9  | F10  |PrtSc |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |  F3  | Home | PgDw | End  |  F3  |             |  F8  | Left | Down |Right | F8   | F11  |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |      |      | CLft |      | CRgt |      |  (   |  )   |      | OSL  | OSDw | OSR  |      | F12  |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
   * `-------------------------------------------------------------------------------------------------'
   */
  [_LOWER] = LAYOUT_5row(
    KC_GRV,  KC_F1,   KC_F2,      KC_F3,   KC_F4,      KC_F5,                          KC_F6,   KC_F7,        KC_F8,        KC_F9,        KC_F10,  KC_PSCR,
    KC_GRV,  KC_F1,   KC_F2,      KC_PGUP, KC_F4,      KC_F5,                          KC_F6,   KC_F7,        KC_UP,        KC_F9,        KC_F10,  KC_PSCR,
    _______, KC_F3,   KC_HOME,    KC_PGDN, KC_END,     _______,                        _______, KC_LEFT,      KC_DOWN,      KC_RGHT,      KC_F8,   KC_F11,
    _______, _______, C(KC_LEFT), _______, C(KC_RGHT), _______,      KC_LPRN, KC_RPRN, _______, LCA(KC_LEFT), LCA(KC_DOWN), LCA(KC_RGHT), _______, _______,
    _______, _______, _______,    _______, _______,    LCTL(KC_SPC), _______, _______, _______, _______,      _______,      _______,      _______, _______
  ),
  /* Calculater
   *
   * ,-----------------------------------------.             ,-----------------------------------------.
   * |      |      |      |      |      |      |             |      |NumLk |  /   |  *   |  -   |      |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |  1   |  2   |  3   |  4   |  5   |             |  6   |  7   |  8   |  9   |  +   |      |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |  @   |  #   |  $   |  %   |  {   |             |  }   |  4   |  5   |  6   |  ,   |      |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |      |  ^   |  &   |  *   |  !   |  [   |      |      |  ]   |  1   |  2   |  3   |  =   |      |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |      |      |      |      |      |      |      |      |      |  0   |  00  |  .   |Enter |      |
   * `-------------------------------------------------------------------------------------------------'
   */
  [_RAISE] = LAYOUT_5row(
    KC_TILD, _______, _______,  _______,  _______, _______,                   _______, KC_NUM,  KC_PSLS, KC_PAST, KC_PMNS, _______,
    _______, KC_1,    KC_2,     KC_3,     KC_4,    KC_5,                      KC_6,    KC_7,    KC_8,    KC_9,    KC_PPLS, _______,
    _______, KC_AT,   KC_HASH,  KC_DLR,   KC_PERC, KC_LCBR,                   KC_RCBR, KC_4,    KC_5,    KC_6,    KC_PCMM, _______,
    _______, KC_CIRC, KC_AMPR,  KC_ASTR,  KC_EXLM, KC_LBRC, _______, _______, KC_RBRC, KC_1,    KC_2,    KC_3,    KC_PEQL, _______,
    _______, _______, _______,  _______,  _______, _______, _______, _______, _______, KC_0,    KC_00,   KC_PDOT, KC_PENT, _______
  ),

  /* Adjust (Lower + Raise)
   * ,-----------------------------------------.             ,-----------------------------------------.
   * |      |  F1  |  F2  |  F3  |  F4  |  F5  |             |  F6  |  F7  |  F8  |  F9  | F10  |      |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |      |      |HueUp |      |      |             |      |SpdDw |BriUp |SpdUp |      | F12  |
   * |------+------+------+------+------+------|             |------+------+------+------+------+------|
   * |      |      |SadUp |HueDw |SadDw |      |             |      |ModeDw|BriDw |ModeUp|      | F11  |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
   * |------+------+------+------+------+------+------+------+------+------+------+------+------+------|
   * |Ripple|      |      |      |      |      |Reset |LEDTgl|      |      |      |      |      |      |
   * `-------------------------------------------------------------------------------------------------'
   */
  [_ADJUST] =  LAYOUT_5row(
    QK_BOOT,    _______, _______,  _______, _______, _______,                   _______, _______,  _______, _______, _______, DB_TOGG,
    RM_TOGG,    _______, RM_PREV,  RM_HUEU, RM_NEXT, _______,                   _______, RM_SPDD,  RM_VALU, RM_SPDU, _______, _______,
    _______,    _______, RM_SATD,  RM_HUED, RM_SATU, _______,                   _______, RM_PREV,  RM_VALD, RM_NEXT, _______, _______,
    _______,    _______, _______,  _______, _______, _______, _______, _______, _______, _______,  _______, _______, _______, _______,
    RM_RIPL,    _______, _______,  _______, _______, _______, RM_RST,  RM_TOGG, _______, _______,  _______, _______, _______, _______
  )
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case ADJUST:
      if (record->event.pressed) {
        layer_on(_ADJUST);
      } else {
        layer_off(_ADJUST);
      }
      return false;
#ifdef RGB_MATRIX_ENABLE
    case RM_RST:
      if (record->event.pressed) {
        eeconfig_update_rgb_matrix_default();
        rgb_matrix_enable();
      }
      return false;
    case RM_RIPL:
      if (record->event.pressed) {
        rgb_matrix_enable();
#  if defined(ENABLE_RGB_MATRIX_MULTISPLASH)
        rgb_matrix_mode(RGB_MATRIX_MULTISPLASH);
#  elif defined(ENABLE_RGB_MATRIX_SOLID_MULTISPLASH)
        rgb_matrix_mode(RGB_MATRIX_SOLID_MULTISPLASH);
#  endif
      }
      return false;
#endif
    REVERSE(KC_SCLN)
    REVERSE(KC_QUOT)
    case KC_00:
      if (record->event.pressed) {
        SEND_STRING("00");
      }
      return false;
  }
  return true;
}

#ifdef OLED_ENABLE
static void render_logo(void) {
  static const char PROGMEM logo[] = {
    0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8a,0x8b,0x8c,0x8d,0x8e,0x8f,0x90,0x91,0x92,0x93,0x94,
    0xa0,0xa1,0xa2,0xa3,0xa4,0xa5,0xa6,0xa7,0xa8,0xa9,0xaa,0xab,0xac,0xad,0xae,0xaf,0xb0,0xb1,0xb2,0xb3,0xb4,
    0xc0,0xc1,0xc2,0xc3,0xc4,0xc5,0xc6,0xc7,0xc8,0xc9,0xca,0xcb,0xcc,0xcd,0xce,0xcf,0xd0,0xd1,0xd2,0xd3,0xd4,
    0};
  oled_write_P(logo, false);
}

static void render_status(void) {
  // Render to mode icon
  static const char PROGMEM os_logo[][2][3] = {{{0x95,0x96,0},{0xb5,0xb6,0}},{{0x97,0x98,0},{0xb7,0xb8,0}}};
  uint8_t os = keymap_config.swap_lalt_lgui ? 1 : 0;
  oled_write_P(os_logo[os][0], false);
  oled_write_P(PSTR("\n"), false);
  oled_write_P(os_logo[os][1], false);

  oled_write_P(PSTR("\nMode: "), false);
  switch (get_highest_layer(layer_state)) {
    case _QWERTY:
      oled_write_ln_P(PSTR("Swan Match"), false);
      break;
    case _RAISE:
      oled_write_ln_P(PSTR("Calculator"), false);
      break;
    case _LOWER:
      oled_write_ln_P(PSTR("Cursor"), false);
      break;
    case _ADJUST:
      oled_write_ln_P(PSTR("Setting"), false);
      break;
    default:
      oled_write_ln_P(PSTR("Undef"), false);
      break;
  }

  // Host Keyboard LED Status
  led_t led_state = host_keyboard_led_state();
  oled_write_P(led_state.num_lock ? PSTR("NUMLOCK  ") : PSTR("         "), false);
  oled_write_P(led_state.caps_lock ? PSTR("CAPS  ") : PSTR("      "), false);
  oled_write_P(led_state.scroll_lock ? PSTR("SCLK") : PSTR("    "), false);
}

bool oled_task_user(void) {
  if (is_keyboard_master()) {
    render_status();
  } else {
    render_logo();
  }
  return false;
}
#endif
