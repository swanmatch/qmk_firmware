/* Copyright 2018-2019 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

/* 128x32 SSD1306 on hardware I2C (D1=SDA, D0=SCL), address 0x3C: QMK OLED defaults. */
#define OLED_FONT_H "keyboards/shirotron/glcdfont.c"
/* The old bundled ssd1306.c dimmed the panel to contrast 0 after init. */
#define OLED_BRIGHTNESS 0
/* The old bundled ssd1306.c never blanked the display. */
#define OLED_TIMEOUT 0
