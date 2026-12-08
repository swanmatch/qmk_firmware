/* Copyright 2026 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

/* Right half is pulled up, left half is pulled down. */
#define SPLIT_HAND_PIN GP11
#define SPLIT_HAND_PIN_LOW_IS_LEFT

#define SPLIT_TRANSACTION_IDS_KB PHANTASIA_SYNC

/* MTCH6102 on I2C1 (SDA GP18 / SCL GP19) on both halves. */
#define I2C_DRIVER I2CD1
#define I2C1_SDA_PIN GP18
#define I2C1_SCL_PIN GP19

#define SPLIT_POINTING_ENABLE
#define POINTING_DEVICE_COMBINED
#define POINTING_DEVICE_TASK_THROTTLE_MS 10
/* The left touch PCB numbers its rows from the bottom (its columns run the same way as on the right one). */
#define POINTING_DEVICE_INVERT_Y

