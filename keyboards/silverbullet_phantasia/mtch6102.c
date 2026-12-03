/* Copyright 2020 sekigon-gonnoc
 * Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include QMK_KEYBOARD_H
#include "mtch6102.h"
#include "i2c_master.h"

#ifndef I2C_TIMEOUT
#    define I2C_TIMEOUT 10
#endif

#define MTCH6102_ADDR (MTCH6102_READ_ADDR << 1)

typedef union {
    struct {
        uint8_t status, x_msb, y_msb, xy_lsb, gesture;
    };
    uint8_t dat[5];
} mtch6102_reg_t;

static bool touched = false;

bool mtch6102_is_touched(void) {
    return touched;
}

bool pointing_device_driver_init(void) {
    uint8_t dat = 0b0011;

    i2c_init();
    i2c_write_register(MTCH6102_ADDR, MTCH6102_REG_MODE, &dat, 1, I2C_TIMEOUT);

    uint8_t default_config[] = {
        0x09, 0x06, 0x06, 0x37, 0x28, 0x85, 0x02, 0x4C, 0x06, 0x10, 0x04, 0x01, 0x01, 0x0A, 0x00, 0x14, 0x14, 0x02,
        0x01, 0x01, 0x05, 0x00, 0x00, 0x40, 0x40, 0x19, 0x19, 0x40, 0x32, 0x00, 0x0C, 0x20, 0x04, 0x2D, 0x2D, 0x25,
    };
    i2c_write_register(MTCH6102_ADDR, MTCH6102_REG_CFG_START, default_config, sizeof(default_config), I2C_TIMEOUT);

    dat = 0x20;
    i2c_write_register(MTCH6102_ADDR, MTCH6102_REG_CMD, &dat, 1, I2C_TIMEOUT);

    dat = 0x10;
    i2c_write_register(MTCH6102_ADDR, MTCH6102_REG_HOLD_TIME, &dat, 1, I2C_TIMEOUT);

    // A pad that is unplugged at boot must not stop the other half's pad,
    // so the init result is ignored and failed reads are skipped instead.
    return true;
}

bool mtch6102_read(mtch6102_data_t *const data) {
    mtch6102_reg_t reg;

    if (i2c_read_register(MTCH6102_ADDR, MTCH6102_REG_STAT, reg.dat, sizeof(reg), I2C_TIMEOUT) != I2C_STATUS_SUCCESS) {
        return false;
    }

    data->gesture = reg.gesture;
    data->status  = reg.status;
    data->x       = (reg.x_msb << 4) | (reg.xy_lsb >> 4);
    data->y       = (reg.y_msb << 4) | (reg.xy_lsb & 0xF);
    return true;
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t report) {
    static bool     was_touched = false;
    static uint16_t last_x      = 0;
    static uint16_t last_y      = 0;
    mtch6102_data_t data;

    report.x = 0;
    report.y = 0;
    report.buttons &= ~(MOUSE_BTN1 | MOUSE_BTN2 | MTCH6102_TOUCH_FLAG);

    if (!mtch6102_read(&data)) {
        touched     = false;
        was_touched = false;
        return report;
    }

    touched = data.status & TOUCH;
    if (touched) {
        // The first frame of a touch only sets the origin, so the cursor does
        // not jump from where the previous touch ended.
        if (was_touched) {
            report.x = (mouse_xy_report_t)(int16_t)(data.y - last_y);
            report.y = (mouse_xy_report_t)(int16_t)(data.x - last_x);
        }
        report.buttons |= MTCH6102_TOUCH_FLAG;
    }
    was_touched = touched;
    last_x      = data.x;
    last_y      = data.y;

    if (data.status & GESTURE) {
        if (data.gesture == GES_TAP) {
            report.buttons |= MOUSE_BTN1;
        } else if (data.gesture == GES_HOLD) {
            report.buttons |= MOUSE_BTN2;
        }
    }
    return report;
}

uint16_t pointing_device_driver_get_cpi(void) {
    return 0;
}

void pointing_device_driver_set_cpi(uint16_t cpi) {}
