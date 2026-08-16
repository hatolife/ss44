// Copyright 2026 SS44 contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keymap_japanese.h"

enum layers {
    _BASE,
    _LOWER,
    _RAISE,
    _NUMPAD,
    _EXTRA,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT_split_3x6_4(
        LT(_NUMPAD, KC_Q), KC_W, KC_E, KC_R, KC_T,              KC_TAB,     JP_AT,   KC_Y, KC_U, KC_I, KC_O, KC_P,
        LALT_T(KC_A),     KC_S, KC_D, LT(_NUMPAD, KC_F), KC_G, JP_MINS,    JP_COLN, KC_H, KC_J, KC_K, KC_L, JP_SCLN,
        KC_Z,             KC_X, LCTL_T(KC_C), KC_V, KC_B,      JP_PIPE,    KC_INT1, KC_N, KC_M, JP_COMM, JP_DOT, JP_SLSH,
                         LT(_RAISE, JP_MHEN), MO(_LOWER), LSFT_T(KC_SPC), LCTL_T(KC_ESC),
                                                                            KC_DEL, KC_BSPC, KC_ENT, LT(_NUMPAD, JP_HENK)
    ),

    [_LOWER] = LAYOUT_split_3x6_4(
        JP_1,    JP_2,    JP_3,    JP_4,    JP_5,    JP_TILD,    _______, JP_6,    JP_7,    JP_8,    JP_9,    JP_0,
        JP_EXLM, JP_DQUO, JP_HASH, JP_DLR,  JP_PERC, JP_CIRC,    _______, JP_AMPR, JP_QUOT, JP_LPRN, JP_RPRN, JP_ASTR,
        JP_LCBR, JP_RCBR, KC_NO,   C(KC_INS), S(KC_INS), _______,
                                                                _______, JP_LBRC, JP_RBRC, KC_NO,   KC_NO,   JP_YEN,
                          _______, _______, _______, _______,    _______, KC_BSPC, KC_ENT,  KC_DEL
    ),

    [_RAISE] = LAYOUT_split_3x6_4(
        KC_NO, KC_NO, KC_NO, KC_NO,  KC_NO,  KC_NO,      KC_NO,   KC_MS_L, KC_MS_D, KC_MS_U, KC_MS_R, KC_WH_U,
        KC_F1, KC_F2, KC_F3, KC_F4,  KC_F5,  KC_F6,      KC_HOME, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, KC_END,
        KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12,     KC_NO,   KC_BTN1, KC_BTN2, KC_BTN3, KC_NO,   KC_WH_D,
                       KC_NO, KC_NO, KC_NO, KC_NO,        _______, _______, _______, KC_NO
    ),

    [_NUMPAD] = LAYOUT_split_3x6_4(
        _______, G(KC_V), G(KC_DOT), KC_NO, KC_LGUI, LSG(KC_S),
                                                            KC_NO, JP_SLSH, JP_7, JP_8, JP_9, JP_ASTR,
        KC_NO, KC_BSPC, KC_DEL, _______, KC_NO, KC_NO,      KC_NO, JP_DOT,  JP_4, JP_5, JP_6, JP_MINS,
        QK_BOOT, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,         KC_NO, JP_0,    JP_1, JP_2, JP_3, JP_SCLN,
                       KC_NO, KC_NO, KC_NO, KC_NO,          _______, _______, _______, _______
    ),

    [_EXTRA] = LAYOUT_split_3x6_4(
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,           KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,           KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,           KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
                      KC_NO, KC_NO, KC_NO, KC_NO,            KC_NO, KC_NO, KC_NO, KC_NO
    )
};
