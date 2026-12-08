/* Copyright 2023 SwanMatch
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

/* The right half is the master. Both halves have an MTCH6102 touch pad. */
#define MASTER_RIGHT

#define SPLIT_POINTING_ENABLE
#define POINTING_DEVICE_COMBINED
#define POINTING_DEVICE_TASK_THROTTLE_MS 10

/* 100 kHz I2C: fewer corrupted touch pad reads on the slave half than 400 kHz. */
#define F_SCL 100000UL
