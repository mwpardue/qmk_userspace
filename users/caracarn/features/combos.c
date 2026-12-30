#include QMK_KEYBOARD_H

#include "combos.h"

bool get_combo_must_tap(uint16_t index, combo_t *combo) {

    uint16_t key;
    uint8_t idx = 0;
    bool combo_must_tap = false;
    while ((key = pgm_read_word(&combo->keys[idx])) != COMBO_END) {
        switch (key) {
            case QK_MOD_TAP...QK_MOD_TAP_MAX:
            case QK_LAYER_TAP...QK_LAYER_TAP_MAX:
            case QK_MOMENTARY...QK_MOMENTARY_MAX:
                combo_must_tap = true;
                break;
            default:
                combo_must_tap = false;
                break;
        }
        if (!combo_must_tap) {
            return false;
        }
        idx += 1;
    }
    return combo_must_tap;
}

uint8_t combo_ref_from_layer(uint8_t layer) {
    switch (get_highest_layer(layer_state)) {
        case _BASE:
        case _GAMING:
        case _GAMENUM:
        case _COLEMAK_DH:
            return _BASE;
    }
    return layer;
}

process_record_result_t process_combos(uint16_t keycode, keyrecord_t *record) {

    switch (keycode) {

        case SM_LOGN:
            if (record->event.pressed) {
                    send_string(secrets[1]);
                    tap_code16(KC_ENTER);
                    return PROCESS_RECORD_RETURN_FALSE;
            }
            break;
    }

    return PROCESS_RECORD_CONTINUE;
}
