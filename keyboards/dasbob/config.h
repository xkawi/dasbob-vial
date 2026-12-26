// Copyright 2022 grooovebob (@grooovebob)
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

/* The left half is always the USB side. */
#define MASTER_LEFT
#define USB_VBUS_PIN GP19

/* OLED uses the board default I2C1 pins: SDA GP2, SCL GP3. */

/* Buzzer */
#define AUDIO_PIN GP5
#define AUDIO_PWM_DRIVER PWMD2
#define AUDIO_PWM_CHANNEL RP2040_PWM_CHANNEL_B
#define AUDIO_STATE_TIMER GPTD4
#define AUDIO_INIT_DELAY
#define AUDIO_CLICKY
#define AUDIO_CLICKY_FREQ_RANDOMNESS 1.0f
#define STARTUP_SONG SONG(STARTUP_SOUND)
#define STARTUP_SOUND E__NOTE(_E6), E__NOTE(_A6), ED_NOTE(_E7),
