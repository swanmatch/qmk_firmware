/*
Copyright 2012-2018 Jun Wako, Jack Humbert, Yiancar

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/*
 * Amatelus73 duplex matrix (custom_lite).
 *
 * Pass 1: drive each row pin low and read the col pins   -> logical rows 0..7
 * Pass 2: drive each col pin low and read the row pins   -> logical rows 8..15
 */

#include "matrix.h"
#include "wait.h"
#include "gpio.h"

#define ROW_PIN_COUNT (MATRIX_ROWS / 2)

static const pin_t row_pins[ROW_PIN_COUNT] = MATRIX_ROW_PINS;
static const pin_t col_pins[MATRIX_COLS]   = MATRIX_COL_PINS;

static inline void select_pin(pin_t pin) {
    gpio_set_pin_output(pin);
    gpio_write_pin_low(pin);
}

static inline void unselect_pin(pin_t pin) {
    gpio_set_pin_input_high(pin);
}

void matrix_init_custom(void) {
    for (uint8_t x = 0; x < ROW_PIN_COUNT; x++) {
        unselect_pin(row_pins[x]);
    }
    for (uint8_t x = 0; x < MATRIX_COLS; x++) {
        unselect_pin(col_pins[x]);
    }
}

static bool read_cols_on_row(matrix_row_t current_matrix[], uint8_t current_row) {
    matrix_row_t last_row_value = current_matrix[current_row];
    current_matrix[current_row] = 0;

    select_pin(row_pins[current_row]);
    wait_us(30);

    for (uint8_t col_index = 0; col_index < MATRIX_COLS; col_index++) {
        uint8_t pin_state = gpio_read_pin(col_pins[col_index]);
        current_matrix[current_row] |= pin_state ? 0 : (MATRIX_ROW_SHIFTER << col_index);
    }

    unselect_pin(row_pins[current_row]);

    return (last_row_value != current_matrix[current_row]);
}

static bool read_rows_on_col(matrix_row_t current_matrix[], uint8_t current_col) {
    bool matrix_changed = false;

    select_pin(col_pins[current_col]);
    wait_us(30);

    for (uint8_t row_index = 0; row_index < ROW_PIN_COUNT; row_index++) {
        uint8_t      tmp            = row_index + ROW_PIN_COUNT;
        matrix_row_t last_row_value = current_matrix[tmp];

        if (gpio_read_pin(row_pins[row_index]) == 0) {
            current_matrix[tmp] |= (MATRIX_ROW_SHIFTER << current_col);
        } else {
            current_matrix[tmp] &= ~(MATRIX_ROW_SHIFTER << current_col);
        }

        if (last_row_value != current_matrix[tmp]) {
            matrix_changed = true;
        }
    }

    unselect_pin(col_pins[current_col]);

    return matrix_changed;
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    bool changed = false;

    for (uint8_t current_row = 0; current_row < ROW_PIN_COUNT; current_row++) {
        changed |= read_cols_on_row(current_matrix, current_row);
    }
    for (uint8_t current_col = 0; current_col < MATRIX_COLS; current_col++) {
        changed |= read_rows_on_col(current_matrix, current_col);
    }

    return changed;
}
