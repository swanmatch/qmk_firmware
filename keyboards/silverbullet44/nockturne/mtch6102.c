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
#define MTCH6102_MAX_FAILURES 5
#define MTCH6102_READ_ATTEMPTS 3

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

static bool read_reg(mtch6102_reg_t *reg) {
    return i2c_read_register(MTCH6102_ADDR, MTCH6102_REG_STAT, reg->dat, sizeof(*reg), I2C_TIMEOUT) == I2C_STATUS_SUCCESS;
}

static bool same_position(const mtch6102_reg_t *a, const mtch6102_reg_t *b) {
    return !((a->status ^ b->status) & TOUCH) && a->x_msb == b->x_msb && a->y_msb == b->y_msb && a->xy_lsb == b->xy_lsb;
}

/*
 * On the slave half some reads come back corrupted, so a read is only used
 * once two consecutive reads agree on the touch bit and the position. The
 * gesture is taken from the first of the pair in case reading clears it.
 */
bool mtch6102_read(mtch6102_data_t *const data) {
    mtch6102_reg_t reg, check;
    bool           agreed = false;

    if (!read_reg(&reg)) {
        return false;
    }
    for (uint8_t i = 0; i < MTCH6102_READ_ATTEMPTS && !agreed; i++) {
        if (!read_reg(&check)) {
            return false;
        }
        agreed = same_position(&reg, &check);
        if (!agreed) {
            reg = check;
        }
    }
    if (!agreed) {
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
    static uint8_t  failures    = 0;
    static bool     hold_clicked = false;
    mtch6102_data_t data;

    report.x = 0;
    report.y = 0;
    report.buttons &= ~(MOUSE_BTN1 | MOUSE_BTN2 | MTCH6102_TOUCH_FLAG);

    if (!mtch6102_read(&data)) {
        // Keep the touch state through a few bad reads so a two-finger
        // gesture is not cut off; a pad that keeps failing counts as released.
        if (failures < MTCH6102_MAX_FAILURES) {
            failures++;
        } else {
            touched     = false;
            was_touched = false;
        }
        if (touched) {
            report.buttons |= MTCH6102_TOUCH_FLAG;
        }
        return report;
    }
    failures = 0;

    touched = data.status & TOUCH;
    if (touched) {
        // The first frame of a touch only sets the origin, so the cursor does
        // not jump from where the previous touch ended.
        // Movement summed over skipped reads can exceed the report range.
        if (was_touched) {
            report.x = CONSTRAIN_HID_XY((int16_t)(data.y - last_y));
            report.y = CONSTRAIN_HID_XY((int16_t)(data.x - last_x));
        }
        report.buttons |= MTCH6102_TOUCH_FLAG;
    }
    was_touched = touched;
    last_x      = data.x;
    last_y      = data.y;

    // The pad keeps reporting the hold gesture while the finger stays down;
    // only the first one in a touch becomes a right click.
    if (!touched) {
        hold_clicked = false;
    }
    if (data.status & GESTURE) {
        if (data.gesture == GES_TAP) {
            report.buttons |= MOUSE_BTN1;
        } else if (data.gesture == GES_HOLD && !hold_clicked) {
            report.buttons |= MOUSE_BTN2;
            hold_clicked = true;
        }
    }
    return report;
}

uint16_t pointing_device_driver_get_cpi(void) {
    return 0;
}

void pointing_device_driver_set_cpi(uint16_t cpi) {}
