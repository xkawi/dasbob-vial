// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/* Same UID as the other DASBOB Vial ports: it identifies the keyboard model. */
#define VIAL_KEYBOARD_UID {0x33, 0x7A, 0x81, 0x10, 0xBF, 0xCB, 0x21, 0x73}

/* Hold Q + P to unlock. */
#define VIAL_UNLOCK_COMBO_ROWS { 0, 4 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 4 }

#define DYNAMIC_KEYMAP_LAYER_COUNT 10

/* Miryoku timing. Vial keeps these in EEPROM, so they are only first-boot
 * defaults; permissive hold, quick tap and Auto Shift are seeded in keymap.c. */
#define TAPPING_TERM 200
#define AUTO_SHIFT_TIMEOUT TAPPING_TERM

#define MOUSEKEY_DELAY 0
#define MOUSEKEY_INTERVAL 16
#define MOUSEKEY_MAX_SPEED 6
#define MOUSEKEY_TIME_TO_MAX 64
#define MOUSEKEY_WHEEL_DELAY 0
#define MOUSEKEY_WHEEL_INTERVAL 50
#define MOUSEKEY_WHEEL_TIME_TO_MAX 100
