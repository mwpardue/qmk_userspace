#include QMK_KEYBOARD_H

#include "caracarn.h"
#include "custom_shortcuts.h"
#include "caracarn_runtime.h"
#include "definitions/keycodes.h"
#include "features/taphold.h"
#include "features/secrets.h"

#include "modules/mwpardue/casemodes/casemodes.h"
#include "modules/mwpardue/super_leader/super_leader.h"

void clear_locked_and_oneshot_mods(void) {
    if (get_oneshot_locked_mods() || get_oneshot_mods()) {
        clear_oneshot_mods();
        clear_oneshot_locked_mods();
        unregister_mods(MOD_LSFT);
        unregister_mods(MOD_LCTL);
        unregister_mods(MOD_LALT);
        unregister_mods(MOD_RALT);
        unregister_mods(MOD_LGUI);
    }
}

void smart_escape(void) {
    bool isOneShotLockedShift = get_oneshot_locked_mods() & MOD_MASK_SHIFT;
    bool isOneShotLockedCtrl = get_oneshot_locked_mods() & MOD_MASK_CTRL;
    bool isOneShotLockedAlt = get_oneshot_locked_mods() & MOD_MASK_ALT;
    bool isOneShotLockedGui = get_oneshot_locked_mods() & MOD_MASK_GUI;
    bool isAnyOneShotLockedMod = isOneShotLockedShift || isOneShotLockedCtrl || isOneShotLockedAlt || isOneShotLockedGui;
    bool kbFeature = is_caps_word_on() || \
        isAnyOneShotLockedMod || \
        host_keyboard_led_state().caps_lock || \
        super_leader_sequence_active() || \
        is_xcase();

    if (kbFeature) {
        if (host_keyboard_led_state().caps_lock) {
            dprintln("Disabling Caps Lock");
            tap_code16(KC_CAPS);
        }
        caps_word_off();
        dprintln("Disabling keyboard feature");
        disable_xcase();
        clear_locked_and_oneshot_mods();
        super_leader_cancel();
        return;
    } else if (IS_LAYER_ON(_FUNCTION) || IS_LAYER_ON(_ADJUST) || IS_LAYER_ON(_HEX)) {
        layer_off(_FUNCTION);
        layer_off(_ADJUST);
        layer_off(_HEX);
        dprintln("SM_ESC function/adjust layer off");
        return;
    } else {
        tap_code16(KC_ESC);
        dprintln("SM_ESC default");
    }
}

// Picks the keys that SELWORD and SELWBAK send.
bool select_word_host_is_mac(void) { return user_config.system.os == MACOS; }

static void set_os(os_t new_os) {
    user_config.system.os = new_os;
    // Save only the OS, so voyterm changes that aren't saved yet stay that way.
    user_config_t saved;
    eeconfig_read_user_datablock(&saved, 0, sizeof(saved));
    saved.system.os = new_os;
    eeconfig_update_user_datablock(&saved, 0, sizeof(saved));
}

// Mod-taps can only send basic keycodes, so shifted symbols are sent here.
static process_record_result_t tap_symbol(keyrecord_t *record, uint16_t symbol) {
    if (record->tap.count == 0 || !record->event.pressed) { return PROCESS_RECORD_CONTINUE; }
    tap_code16(symbol);
    return PROCESS_RECORD_RETURN_FALSE;
}

process_record_result_t process_custom_shortcuts(uint16_t keycode, keyrecord_t *record) {
    uint8_t mods    = get_mods() | get_oneshot_mods() | get_oneshot_locked_mods();
    bool    isCtrl  = mods & MOD_MASK_CTRL;
    bool    isShift = mods & MOD_MASK_SHIFT;
    bool    isAlt   = mods & MOD_MASK_ALT;

    switch (keycode) {

        case DF_LAYR:
            if (record->event.pressed) {
                switch (get_highest_layer(default_layer_state)) {
                    case _BASE:
                        set_single_persistent_default_layer(_GAMING);
                        break;
                    case _GAMING:
                        set_single_persistent_default_layer(_COLEMAK_DH);
                        break;
                    case _COLEMAK_DH:
                        set_single_persistent_default_layer(_BASE);
                        break;
                    default:
                        set_single_persistent_default_layer(_BASE);
                        break;
                }
            }
            return PROCESS_RECORD_RETURN_FALSE;

        case DF_LYR1:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_BASE);
                layer_off(_FUNCTION);
            }
            return PROCESS_RECORD_RETURN_FALSE;

        case DF_LYR2:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_GAMING);
                layer_off(_FUNCTION);
            }
            return PROCESS_RECORD_RETURN_FALSE;

        case DF_LYR3:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_COLEMAK_DH);
                layer_off(_FUNCTION);
            }
            return PROCESS_RECORD_RETURN_FALSE;

        case DF_LYR4:
            if (record->event.pressed) {
                set_single_persistent_default_layer(_GAMENUM);
                layer_off(_FUNCTION);
            }
            return PROCESS_RECORD_RETURN_FALSE;

         case SM_SWIT: if (record->event.pressed) {
              layer_on(_APPSWITCH);
              register_mods(MOD_MASK_GUI);
              tap_code16(KC_TAB);
            } else {
              layer_off(_APPSWITCH);
              unregister_mods(MOD_MASK_GUI);
              }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

        case XCASE:
            if (record->event.pressed) {
                if (isCtrl || host_keyboard_led_state().caps_lock) {
                    tap_code16(KC_CAPS);
                    dprintln("caps_lock");
                    return PROCESS_RECORD_RETURN_FALSE;
                }

                if (isAlt) {
                    caps_word_on();
                    dprintln("ALT caps_word_on");
                    return PROCESS_RECORD_RETURN_FALSE;
                }

                if (isShift) {
                    caps_word_on();
                    dprintln("caps_word_on");
                }

                enable_xcase();
                dprintln("enable_xcase");
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;
        break;

        case SM_ESC:
            if (record->event.pressed) {
                smart_escape();
            }
            return PROCESS_RECORD_RETURN_FALSE;
        break;

        case TG_MAC:
            if (record->event.pressed) { set_os(MACOS); }
            return PROCESS_RECORD_RETURN_FALSE;

        case TG_WIN:
            if (record->event.pressed) { set_os(WINDOWS); }
            return PROCESS_RECORD_RETURN_FALSE;

        case TG_LIN:
            if (record->event.pressed) { set_os(LINUX); }
            return PROCESS_RECORD_RETURN_FALSE;

        case ADJ_LYR:
            if (record->event.pressed) {
                layer_on(_ADJUST);
                return PROCESS_RECORD_RETURN_FALSE;
            }
        return PROCESS_RECORD_RETURN_TRUE;

        case ADJ_EXT:
            if (record->event.pressed) {
                layer_off(_ADJUST);
                return PROCESS_RECORD_RETURN_FALSE;
            }
        return PROCESS_RECORD_RETURN_TRUE;

        case TIPS:
            if(record->event.pressed) {
                clear_mods();
                clear_weak_mods();
                SEND_STRING("trueipsolutions.com");
            }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

        case SM_ANON:
            if(record->event.pressed) {
                clear_mods();
                clear_weak_mods();
                SEND_STRING("caracarn.anonaddy.com");
            }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

        case M_EXIT:
            if(record->event.pressed) {
                clear_mods();
                clear_weak_mods();
                SEND_STRING("exit");
                tap_code16(KC_ENTER);
            }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

        case RGB_SLD:
            if (record->event.pressed) {
                    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;
        break;

        case RGB_REC:
            if (record->event.pressed) {
                    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_REACTIVE_SIMPLE);
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;
        break;

        case HTTPS:
            if (record->event.pressed) {
                send_string_with_delay("https://", MACRO_TIMER);
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;

        case MEH_LDR:
            if (record->event.pressed) {
                if (record->tap.count > 0) {
                    super_leader_start();
                return PROCESS_RECORD_RETURN_FALSE;
                }
            return PROCESS_RECORD_CONTINUE;
            }
            break;

        case CTL_AT:
            return tap_symbol(record, KC_AT);

        case ALT_BSL:
            return tap_symbol(record, KC_BSLS);

        case SFT_LPR:
            return tap_symbol(record, KC_LPRN);

        case GUI_RPR:
            return tap_symbol(record, KC_RPRN);

        case GH_PR:
            if (record->event.pressed) {
                send_string_with_delay("PR#", MACRO_TIMER);
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

        case GH_IS:
            if (record->event.pressed) {
                send_string_with_delay("I#", MACRO_TIMER);
                return PROCESS_RECORD_RETURN_FALSE;
            }
            return PROCESS_RECORD_RETURN_FALSE;
            break;

    }
    return PROCESS_RECORD_CONTINUE;
}
