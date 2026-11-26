/* Copyright 2021 swanmatch
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "quantum.h"
#include "i2c_master.h"
#include "pointing_device.h"
#include "debug.h"
#include "mtch6102.h"

void keyboard_post_init_kb(void) {
    debug_enable = true;
    debug_mouse  = true;
    debug_matrix = true;
    keyboard_post_init_user();
}

/* MTCH6102 touch pad as a custom pointing device driver */
bool pointing_device_driver_init(void) {
    wait_ms(100);
    i2c_init();
    init_mtch6102();
    // The original firmware ignored the init result and kept polling the pad,
    // so always report success to keep pointing_device_task() running.
    return true;
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
    static int      cnt = 0;
    static uint16_t last_read_time;
    mtch6102_data_t mtch6102_data;
    bool            is_valid = false;

    if (timer_elapsed(last_read_time) > 15) {
        last_read_time = timer_read();
        is_valid       = read_mtch6102(&mtch6102_data);
    }

    if (is_valid) {
        report_mouse_t mouse_rep = {0};
        if (process_mtch6102(&mtch6102_data, &mouse_rep)) {
            mouse_report = mouse_rep;
        }

        if (++cnt % 10 == 0) {
            if (debug_mouse) {
                dprintf("0x%02X 0x%02X %d %d\n", mtch6102_data.status, mtch6102_data.gesture, mtch6102_data.x, mtch6102_data.y);
            }
        }
    }

    return mouse_report;
}
