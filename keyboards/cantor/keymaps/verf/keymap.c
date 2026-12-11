// Copyright 2022 Diego Palacios (@diepala)
// SPDX-License-Identifier: GPL-2.0

#include QMK_KEYBOARD_H

enum layers {
    BASE,
    SYM,
    FUNC,
    NUM,
    GAME,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * BASE (Gallman)
     */
    [BASE] = LAYOUT_split_3x6_3(
        KC_ESC,  KC_P, KC_L, KC_D, KC_W, KC_K, /* */ KC_J, KC_F, KC_O,    KC_U,   KC_SCLN, KC_BSPC,
        KC_TAB,  KC_N, KC_R, KC_T, KC_S, KC_G, /* */ KC_Y, KC_H, KC_A,    KC_E,   KC_I,    KC_QUOT,
        KC_LCTL, KC_Z, KC_X, KC_C, KC_V, KC_B, /* */ KC_Q, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_GRV,
                        MO(SYM), KC_SPC, KC_LSFT, /* */ KC_LALT, KC_ENT, MO(FUNC)
    ),
    /*
     * SYM
     */
    [SYM] = LAYOUT_split_3x6_3(
        KC_TRNS, LALT(KC_1), LALT(KC_2), LALT(KC_3), LALT(KC_4), KC_AMPR, /* */ KC_PLUS, KC_UNDS, KC_LBRC, KC_RBRC, KC_COLN, KC_PIPE,
        KC_TRNS, OS_LGUI,    OS_LCTL,    OS_LSFT,    OS_LALT,    KC_PERC, /* */ KC_MINS, KC_EQL,  KC_LPRN, KC_RPRN, KC_EXLM, KC_BSLS,
        KC_TRNS, S(KC_COMM), S(KC_DOT),  KC_AT,      KC_HASH,    KC_ASTR, /* */ KC_CIRC, KC_DLR,  KC_LCBR, KC_RCBR, KC_QUES, KC_TILD,
                                         KC_TRNS,    KC_TRNS,    KC_TRNS, /* */ KC_TRNS, KC_TRNS, MO(NUM)
    ),
    /*
     * FUNC
     */
    [FUNC] = LAYOUT_split_3x6_3(
        KC_TRNS, KC_NO,   KC_NO,   KC_NO,   KC_NO,   KC_NO,   /* */ KC_HOME, KC_PGUP, KC_PGDN, KC_END,  LCA(KC_DEL), KC_DEL,
        CW_TOGG, KC_LGUI, OS_LCTL, OS_LSFT, OS_LALT, KC_NO,   /* */ KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_NO,       KC_NO,
        KC_TRNS, KC_NO,   KC_NO,   KC_NO,   MS_WHLU, MS_WHLD, /* */ MS_LEFT, MS_RGHT, KC_NO,   KC_NO,   KC_NO,       TO(GAME),
                                   MO(NUM), KC_TRNS, KC_TRNS, /* */ KC_TRNS, KC_TRNS, KC_TRNS
    ),
    /*
     * NUM
     */
    [NUM] = LAYOUT_split_3x6_3(
        KC_F1,   KC_F2, KC_F3, KC_F4,   KC_F5,   KC_F6,   /* */ KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        KC_TRNS, KC_1,  KC_2,  KC_3,    KC_4,    KC_5,    /* */ KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
        KC_TRNS, KC_NO, KC_NO, KC_NO,   KC_NO,   KC_EQL,  /* */ KC_MINS, KC_PLUS, KC_COMM, KC_DOT,  KC_SLSH, QK_BOOT,
                               KC_TRNS, KC_TRNS, KC_TRNS, /* */ KC_TRNS, KC_TRNS, KC_TRNS
    ),
    /*
     * GAME: shifted QWERTY with dedicated 1/2/3 on the left.
     * Enter with FUNC + bottom-right key. Exit with the right inner thumb.
     */
    [GAME] = LAYOUT_split_3x6_3(
        KC_TAB,  KC_1, KC_Q, KC_W, KC_E, KC_R,   /* */ KC_T,     KC_Y,   KC_U,    KC_I,   KC_O,    KC_P,
        KC_LCTL, KC_2, KC_A, KC_S, KC_D, KC_F,   /* */ KC_G,     KC_H,   KC_J,    KC_K,   KC_L,    KC_SCLN,
        KC_LSFT, KC_3, KC_Z, KC_X, KC_C, KC_V,   /* */ KC_B,     KC_N,   KC_M,    KC_COMM, KC_DOT, KC_SLSH,
                           KC_ESC, KC_SPC, KC_LALT, /* */ TO(BASE), KC_ENT, KC_BSPC
    ),
};

layer_state_t layer_state_set_user(layer_state_t state) {
    if (layer_state_cmp(state, GAME) && !layer_state_is(GAME)) {
        clear_oneshot_mods();
        caps_word_off();
    }
    return state;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        // Also suppress release events for OS keys, since we handle
        // everything via add_oneshot_mods() on press.
        switch (keycode) {
            case OS_LGUI:
            case OS_LCTL:
            case OS_LSFT:
            case OS_LALT:
                return false;
        }
        return true;
    }

    switch (keycode) {
        case OS_LGUI:
            add_oneshot_mods(MOD_LGUI);
            return false;
        case OS_LCTL:
            add_oneshot_mods(MOD_LCTL);
            return false;
        case OS_LSFT:
            add_oneshot_mods(MOD_LSFT);
            return false;
        case OS_LALT:
            add_oneshot_mods(MOD_LALT);
            return false;
    }

    return true;
}
