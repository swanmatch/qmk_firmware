// Copyright 2019 swanmatch
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#ifdef RGBLIGHT_ENABLE

// 6 LEDs on each half (12 in total)
#undef RGBLIGHT_LED_COUNT
#define RGBLIGHT_LED_COUNT 12
#define RGBLED_SPLIT {6, 6}

#define RGBLIGHT_EFFECT_BREATHING
#define RGBLIGHT_EFFECT_RAINBOW_MOOD
#define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#define RGBLIGHT_EFFECT_SNAKE

#define RGBLIGHT_EFFECT_SNAKE_LENGTH RGBLIGHT_LED_COUNT

#endif
