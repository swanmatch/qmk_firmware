/* Copyright 2020 sekigon-gonnoc
 * Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t  status;
    uint8_t  gesture;
    uint16_t x;
    uint16_t y;
} mtch6102_data_t;

typedef enum {
    TOUCH   = 1 << 0,
    GESTURE = 1 << 1,
} MTCH6102_STAT_BIT;

#define MTCH6102_READ_ADDR 0x25
#define MTCH6102_REG_STAT 0x10
#define MTCH6102_REG_CMD 0x04
#define MTCH6102_REG_MODE 0x05
#define MTCH6102_REG_CFG_START 0x20
#define MTCH6102_REG_HOLD_TIME 0x3C

typedef enum { GES_TAP = 0x10, GES_HOLD = 0x11, GES_DOUBLE_TAP = 0x20 } MTCH6102_GESTURE_CODE;

/*
 * The split transport only carries a report_mouse_t, so the touch state of
 * each pad travels in the otherwise unused 8th button bit. It is stripped
 * again in pointing_device_task_combined_kb() before anything reaches the host.
 */
#define MTCH6102_TOUCH_FLAG (1 << 7)

bool mtch6102_read(mtch6102_data_t *const data);
/* Touch state of the pad on this half, updated whenever the pad is polled. */
bool mtch6102_is_touched(void);
