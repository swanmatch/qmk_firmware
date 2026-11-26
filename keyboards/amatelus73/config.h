/*
Copyright 2020 swanmatch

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

#pragma once

/*
 * Duplex matrix: 8 row pins x 5 col pins are scanned in both directions
 * (see matrix.c), giving a logical 16 x 5 matrix.
 */
#define MATRIX_ROWS 16
#define MATRIX_COLS 5

#ifdef AUDIO_ENABLE
#    define STARTUP_SONG SONG(STARTUP_SOUND)
#    define AUDIO_CLICKY
#    define AUDIO_CLICKY_FREQ_RANDOMNESS 1.0f
#endif

#ifdef OLED_ENABLE
#    define OLED_TIMEOUT 0
#endif
