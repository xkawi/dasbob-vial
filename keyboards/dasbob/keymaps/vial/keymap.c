// Copyright 2022 Manna Harbour (Miryoku layers, https://github.com/manna-harbour/miryoku)
// Copyright 2022 grooovebob (DASBOB logo)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "qmk_settings.h"

enum miryoku_layers { U_BASE, U_EXTRA, U_TAP, U_BUTTON, U_NAV, U_MOUSE, U_MEDIA, U_NUM, U_SYM, U_FUN, U_LAYER_COUNT };

// Tap dances: 0 is the bootloader, 1 + n locks layer n as the default layer.
// All need a double tap. Vial owns the table; seed_miryoku_defaults() fills it.
#define U_TD_BOOT 0
#define U_TD_U_BASE (1 + U_BASE)
#define U_TD_U_EXTRA (1 + U_EXTRA)
#define U_TD_U_TAP (1 + U_TAP)
#define U_TD_U_NAV (1 + U_NAV)
#define U_TD_U_MOUSE (1 + U_MOUSE)
#define U_TD_U_MEDIA (1 + U_MEDIA)
#define U_TD_U_NUM (1 + U_NUM)
#define U_TD_U_SYM (1 + U_SYM)
#define U_TD_U_FUN (1 + U_FUN)

#define U_NA KC_NO // present but not available for use
#define U_NU KC_NO // available but not used

// Miryoku default clipboard keys
#define U_RDO KC_AGIN
#define U_PST S(KC_INS)
#define U_CPY C(KC_INS)
#define U_CUT S(KC_DEL)
#define U_UND KC_UNDO

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [U_BASE] = LAYOUT_split_3x5_3(
        KC_Q,               KC_W,               KC_E,               KC_R,               KC_T,               KC_Y,               KC_U,               KC_I,               KC_O,               KC_P,
        LGUI_T(KC_A),       LALT_T(KC_S),       LCTL_T(KC_D),       LSFT_T(KC_F),       KC_G,               KC_H,               LSFT_T(KC_J),       LCTL_T(KC_K),       LALT_T(KC_L),       LGUI_T(KC_QUOT),
        LT(U_BUTTON,KC_Z),  ALGR_T(KC_X),       KC_C,               KC_V,               KC_B,               KC_N,               KC_M,               KC_COMM,            ALGR_T(KC_DOT),     LT(U_BUTTON,KC_SLSH),
                                                LT(U_MEDIA,KC_ESC), LT(U_NAV,KC_SPC),   LT(U_MOUSE,KC_TAB), LT(U_SYM,KC_ENT),   LT(U_NUM,KC_BSPC),  LT(U_FUN,KC_DEL)
    ),

    [U_EXTRA] = LAYOUT_split_3x5_3(
        KC_Q,               KC_W,               KC_E,               KC_R,               KC_T,               KC_Y,               KC_U,               KC_I,               KC_O,               KC_P,
        LGUI_T(KC_A),       LALT_T(KC_S),       LCTL_T(KC_D),       LSFT_T(KC_F),       KC_G,               KC_H,               LSFT_T(KC_J),       LCTL_T(KC_K),       LALT_T(KC_L),       LGUI_T(KC_QUOT),
        LT(U_BUTTON,KC_Z),  ALGR_T(KC_X),       KC_C,               KC_V,               KC_B,               KC_N,               KC_M,               KC_COMM,            ALGR_T(KC_DOT),     LT(U_BUTTON,KC_SLSH),
                                                LT(U_MEDIA,KC_ESC), LT(U_NAV,KC_SPC),   LT(U_MOUSE,KC_TAB), LT(U_SYM,KC_ENT),   LT(U_NUM,KC_BSPC),  LT(U_FUN,KC_DEL)
    ),

    [U_TAP] = LAYOUT_split_3x5_3(
        KC_Q,               KC_W,               KC_F,               KC_P,               KC_B,               KC_J,               KC_L,               KC_U,               KC_Y,               KC_QUOT,
        KC_A,               KC_R,               KC_S,               KC_T,               KC_G,               KC_M,               KC_N,               KC_E,               KC_I,               KC_O,
        KC_Z,               KC_X,               KC_C,               KC_D,               KC_V,               KC_K,               KC_H,               KC_COMM,            KC_DOT,             KC_SLSH,
                                                KC_ESC,             KC_SPC,             KC_TAB,             KC_ENT,             KC_BSPC,            KC_DEL
    ),

    [U_BUTTON] = LAYOUT_split_3x5_3(
        U_UND,              U_CUT,              U_CPY,              U_PST,              U_RDO,              U_RDO,              U_PST,              U_CPY,              U_CUT,              U_UND,
        KC_LGUI,            KC_LALT,            KC_LCTL,            KC_LSFT,            U_NU,               U_NU,               KC_LSFT,            KC_LCTL,            KC_LALT,            KC_LGUI,
        U_UND,              U_CUT,              U_CPY,              U_PST,              U_RDO,              U_RDO,              U_PST,              U_CPY,              U_CUT,              U_UND,
                                                MS_BTN3,            MS_BTN1,            MS_BTN2,            MS_BTN2,            MS_BTN1,            MS_BTN3
    ),

    [U_NAV] = LAYOUT_split_3x5_3(
        TD(U_TD_BOOT),      TD(U_TD_U_TAP),     TD(U_TD_U_EXTRA),   TD(U_TD_U_BASE),    U_NA,               U_RDO,              U_PST,              U_CPY,              U_CUT,              U_UND,
        KC_LGUI,            KC_LALT,            KC_LCTL,            KC_LSFT,            U_NA,               CW_TOGG,            KC_LEFT,            KC_DOWN,            KC_UP,              KC_RGHT,
        U_NA,               KC_ALGR,            TD(U_TD_U_NUM),     TD(U_TD_U_NAV),     U_NA,               KC_INS,             KC_HOME,            KC_PGDN,            KC_PGUP,            KC_END,
                                                U_NA,               U_NA,               U_NA,               KC_ENT,             KC_BSPC,            KC_DEL
    ),

    [U_MOUSE] = LAYOUT_split_3x5_3(
        TD(U_TD_BOOT),      TD(U_TD_U_TAP),     TD(U_TD_U_EXTRA),   TD(U_TD_U_BASE),    U_NA,               U_RDO,              U_PST,              U_CPY,              U_CUT,              U_UND,
        KC_LGUI,            KC_LALT,            KC_LCTL,            KC_LSFT,            U_NA,               U_NU,               MS_LEFT,            MS_DOWN,            MS_UP,              MS_RGHT,
        U_NA,               KC_ALGR,            TD(U_TD_U_SYM),     TD(U_TD_U_MOUSE),   U_NA,               U_NU,               MS_WHLL,            MS_WHLD,            MS_WHLU,            MS_WHLR,
                                                U_NA,               U_NA,               U_NA,               MS_BTN2,            MS_BTN1,            MS_BTN3
    ),

    [U_MEDIA] = LAYOUT_split_3x5_3(
        TD(U_TD_BOOT),      TD(U_TD_U_TAP),     TD(U_TD_U_EXTRA),   TD(U_TD_U_BASE),    U_NA,               U_NU,               U_NU,               U_NU,               U_NU,               U_NU,
        KC_LGUI,            KC_LALT,            KC_LCTL,            KC_LSFT,            U_NA,               U_NU,               KC_MPRV,            KC_VOLD,            KC_VOLU,            KC_MNXT,
        U_NA,               KC_ALGR,            TD(U_TD_U_FUN),     TD(U_TD_U_MEDIA),   U_NA,               U_NU,               U_NU,               U_NU,               U_NU,               U_NU,
                                                U_NA,               U_NA,               U_NA,               KC_MSTP,            KC_MPLY,            KC_MUTE
    ),

    [U_NUM] = LAYOUT_split_3x5_3(
        KC_LBRC,            KC_7,               KC_8,               KC_9,               KC_RBRC,            U_NA,               TD(U_TD_U_BASE),    TD(U_TD_U_EXTRA),   TD(U_TD_U_TAP),     TD(U_TD_BOOT),
        KC_SCLN,            KC_4,               KC_5,               KC_6,               KC_EQL,             U_NA,               KC_LSFT,            KC_LCTL,            KC_LALT,            KC_LGUI,
        KC_GRV,             KC_1,               KC_2,               KC_3,               KC_BSLS,            U_NA,               TD(U_TD_U_NUM),     TD(U_TD_U_NAV),     KC_ALGR,            U_NA,
                                                KC_DOT,             KC_0,               KC_MINS,            U_NA,               U_NA,               U_NA
    ),

    [U_SYM] = LAYOUT_split_3x5_3(
        KC_LCBR,            KC_AMPR,            KC_ASTR,            KC_LPRN,            KC_RCBR,            U_NA,               TD(U_TD_U_BASE),    TD(U_TD_U_EXTRA),   TD(U_TD_U_TAP),     TD(U_TD_BOOT),
        KC_COLN,            KC_DLR,             KC_PERC,            KC_CIRC,            KC_PLUS,            U_NA,               KC_LSFT,            KC_LCTL,            KC_LALT,            KC_LGUI,
        KC_TILD,            KC_EXLM,            KC_AT,              KC_HASH,            KC_PIPE,            U_NA,               TD(U_TD_U_SYM),     TD(U_TD_U_MOUSE),   KC_ALGR,            U_NA,
                                                KC_LPRN,            KC_RPRN,            KC_UNDS,            U_NA,               U_NA,               U_NA
    ),

    [U_FUN] = LAYOUT_split_3x5_3(
        KC_F12,             KC_F7,              KC_F8,              KC_F9,              KC_PSCR,            U_NA,               TD(U_TD_U_BASE),    TD(U_TD_U_EXTRA),   TD(U_TD_U_TAP),     TD(U_TD_BOOT),
        KC_F11,             KC_F4,              KC_F5,              KC_F6,              KC_SCRL,            U_NA,               KC_LSFT,            KC_LCTL,            KC_LALT,            KC_LGUI,
        KC_F10,             KC_F1,              KC_F2,              KC_F3,              KC_PAUS,            U_NA,               TD(U_TD_U_FUN),     TD(U_TD_U_MEDIA),   KC_ALGR,            U_NA,
                                                KC_APP,             KC_SPC,             KC_TAB,             U_NA,               U_NA,               U_NA
    ),
};
// clang-format on

_Static_assert(ARRAY_SIZE(keymaps) == U_LAYER_COUNT, "every Miryoku layer needs a keymap");
_Static_assert(DYNAMIC_KEYMAP_LAYER_COUNT == U_LAYER_COUNT, "Vial layer count must match Miryoku");

// ---------------------------------------------------------------------------
// First-boot defaults for what Vial keeps in EEPROM
// ---------------------------------------------------------------------------

#define SEED_MARKER 0x4D495259 // "MIRY"

// Vial resets its EEPROM area after every new build, so ask for a new seed too.
void via_init_kb(void) {
    if (!via_eeprom_is_valid()) {
        eeconfig_update_user(0);
    }
}

static void set_setting(uint16_t id, uint16_t value) {
    qmk_settings_set(id, &value, sizeof(value));
}

static void seed_miryoku_defaults(void) {
    vial_tap_dance_entry_t td = {.on_double_tap = QK_BOOT, .custom_tapping_term = TAPPING_TERM};
    dynamic_keymap_set_tap_dance(U_TD_BOOT, &td);
    for (uint8_t layer = 0; layer < U_LAYER_COUNT; layer++) {
        td.on_double_tap = DF(layer);
        dynamic_keymap_set_tap_dance(1 + layer, &td);
    }

    // Shift + Caps Word = Caps Lock
    const vial_key_override_entry_t caps = {
        .trigger         = CW_TOGG,
        .replacement     = KC_CAPS,
        .layers          = 0xFFFF,
        .trigger_mods    = MOD_MASK_SHIFT,
        .suppressed_mods = MOD_MASK_SHIFT,
        .options         = vial_ko_enabled | vial_ko_option_activation_trigger_down | vial_ko_option_activation_required_mod_down | vial_ko_option_activation_negative_mod_up,
    };
    dynamic_keymap_set_key_override(0, &caps);

    // IDs come from quantum/qmk_settings.c
    set_setting(3, 1 | 16); // Auto Shift on, but not for letters
    set_setting(22, 1);     // permissive hold
    set_setting(25, 0);     // quick tap term: tap then hold always holds
}

// Vial has already loaded its tables from EEPROM by now, so reload them after
// seeding or the tap dances would stay dead until the next power cycle.
void keyboard_post_init_user(void) {
    if (eeconfig_read_user() != SEED_MARKER) {
        seed_miryoku_defaults();
        eeconfig_update_user(SEED_MARKER);
        vial_init();
    }
}

// ---------------------------------------------------------------------------
// OLED
// ---------------------------------------------------------------------------

#ifdef OLED_ENABLE
static const char *const layer_names[] = {"Base  ", "Extra ", "Tap   ", "Button", "Nav   ", "Mouse ", "Media ", "Num   ", "Sym   ", "Fun   "};
_Static_assert(ARRAY_SIZE(layer_names) == U_LAYER_COUNT, "every layer needs a name");

static void render_status(void) {
    const uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    const led_t   leds  = host_keyboard_led_state();

    oled_set_cursor(0, 0);
    oled_write_P(PSTR("DASBOB  Miryoku"), false);
    oled_set_cursor(0, 1);
    oled_write_P(PSTR("Layer: "), false);
    oled_write(layer < U_LAYER_COUNT ? layer_names[layer] : "?     ", false);
    oled_set_cursor(0, 2);
    oled_write_P(PSTR("WPM:   "), false);
    oled_write(get_u8_str(get_current_wpm(), ' '), false);
    oled_set_cursor(0, 3);
    oled_write_P(leds.caps_lock ? PSTR("CAPS ") : PSTR("     "), false);
    oled_write_P(leds.num_lock ? PSTR("NUM") : PSTR("   "), false);
}

static void render_logo(void) {
    // clang-format off
    static const char PROGMEM dasbob_logo[] = {
        0,  0,  0,  0,  0,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,  0,  0,  0,  0,  0,128,128,128,192,192,192,192,192,192,192,192,192,192,192,128,128,  0,  0,  0,  0,  0,  0,  0,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,  0,  0,  0,  0,  0,128,128,128,128,128,128,128,128,128,128,128,128,128,  0,  0,  0,128,128,128,128,128,192,192,192,192,192,  0,  0,  0,128,128,128,128,128,128,128,128,128,  0,  0,  0,  0,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,128,  0,  0,
        0,  0,126,127,255,255,255,255,255,255,255,199,247,255,255,255,255,255,255,255,255,127,252,255,255,255,255,255,255,255,255,255, 15,127,255,255,255,255,255,255,255,255,254,248,  0,126,127,255,255,255,255,255,255,255,199,247,255,255,255,255,255,255,255,255,127,126,255,255,255,255,255,255,255,255,239,239,239,239,207,223,223,223,159, 63,  0,  7, 63,255,255,255,255,255,255,255,254, 14,254,255,255,255,255,255,255,255, 63,241,252,254,255,255,255,255,255,255,255, 31,255,255,255,255,255,255,255,255,255,255,128,  0,
        0,  0,126,255,255,255,255,255,255,255,255,227,255,255,255,255,255,255,255,255,255,  0, 15, 63,127,255,255,255,255,255,255,255,248,255,255,255,255,255,255,255,255,127, 63,  7,  0,126,255,255,255,255,255,255,255,255,227,255,255,255,255,255,255,255,255,255,128,252,253,249,249,251,251,251,251,251,255,255,255,255,255,255,255,255,127, 30,  0,  0,  0,  3, 31,255,255,255,255,255,255,255,255,255,255,255,255,255,255,  7,  0, 63,255,255,255,255,255,255,255,255,255,248,255,255,255,255,255,255,255,255,255,255,255,  0,
        0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,
        };
    // clang-format on
    oled_write_raw_P(dasbob_logo, sizeof(dasbob_logo));
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_logo();
    }
    return false;
}
#endif
