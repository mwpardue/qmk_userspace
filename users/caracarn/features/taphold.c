#include QMK_KEYBOARD_H

#include "taphold.h"
#include "features/custom_shortcuts.h"
#include "features/tapdance.h"
#include "caracarn_runtime.h"

uint16_t get_tapping_term_result(uint16_t keycode) {
    switch (keycode) {
        case LOL_THM:
        case LIL_THM:
            return g_tapping_term + 40;
        case OSMLSFT:
        case OSMLCTL:
        case OSMLALT:
        case OSMLGUI:
        case TD_PAST:
        case TD_COPY:
        case TD_SSFL:
        case TD_SNIP:
        case LIR_THM:
        case MEH_LDR:
        case VIM_X:
        case CTL_AT:
        case ALT_BSL:
        case SFT_LPR:
        case GUI_RPR:
        case GUI_BSL:
        case CTL_QUO:
        case CA_TAB:
          return g_tapping_term + 100;
        case LHM_A:
        case LQM_S:
        case LHM_F:
        case LCM_R:
        case LCM_T:
        case RCM_N:
        case RCM_I:
        case RCM_O:
        case RHM_J:
        case RHM_L:
        case RHM_SCN:
        case RHM_K:
        case LHM_D:
        case CA_Z:
        case CA_DOT:
        case CA_X:
        case CA_QUOT:
          return user_config.tapping_term.modtap;
        case SFT_Z:
            return user_config.tapping_term.shift;
        default:
            return g_tapping_term;
    }
}

uint16_t get_quick_tap_term_result(uint16_t keycode) {
    switch (keycode) {
        case LHM_A:
        case LQM_S:
        case LHM_F:
        case RHM_SCN:
        case LOL_THM:
        case LIR_THM:
            return 0;
    }
    switch (keycode) {
        case QK_MOD_TAP...QK_MOD_TAP_MAX:
        case QK_LAYER_TAP...QK_LAYER_TAP_MAX:
        case QK_MOMENTARY...QK_MOMENTARY_MAX:
        case OSMLSFT:
        case OSMLCTL:
        case OSMLALT:
        case OSMLGUI:
            return 175;
        default:
            return 0;
    }
}

bool get_hold_on_other_key_press_result(uint16_t keycode) {
    switch (keycode) {
        case LOL_THM:
        case SFT_Z:
            // Immediately select the hold action when another key is pressed.
            return true;
        default:
            return false;
    }
}

bool get_permissive_hold_result(uint16_t keycode) {
    switch (keycode) {
        case LHM_A:
        case LHM_F:
        case RHM_J:
        case RHM_L:
        case RHM_SCN:
        case LQM_S:
        case LHM_D:
        case RHM_K:
        case SFT_QUE:
        case CA_Z:
        case CA_QUOT:
            // Immediately select the hold action when another key is tapped.
            return true;
        default:
            // Do not select the hold action when another key is tapped.
            return false;
    }
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record, uint16_t prev_keycode) {
    dprintln("[TAP_FLOW_CUSTOM] get_flow_tap_term.");
    if (keycode == SFT_Z || keycode == SFT_QUE) {
        uint16_t term = keycode == SFT_Z ? user_config.tapping_term.z_flow : user_config.tapping_term.slash_flow;
        // Capitals usually follow a space; a slash in a path or a z mid-word follows another character closely.
        if (prev_keycode == LIR_THM || prev_keycode == KC_SPC) { return 0; }
        switch (prev_keycode) {
            case KC_GRV:
            case KC_TILD:
            case KC_1 ... KC_0:
                return term;
        }
        return is_flow_tap_key(prev_keycode) ? term : 0;
    }
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        dprintln("[TAP_FLOW_CUSTOM] get_flow_tap_term->is_flow_tap_key.");
        switch(keycode) {
            case RHM_J:
            case RHM_L:
            case KC_H:
                if (prev_keycode == CA_Z) {
                    dprintln("[TAP_FLOW_CUSTOM] get_flow_tap_term->prev_keycode CA_Z case");
                    return 0;
                } else {
                    dprintln("[TAP_FLOW_CUSTOM] get_flow_tap_term->prev_keycode not CA_Z case");
                    return user_config.tapping_term.gqt;
                }

            case LHM_D:
            case RHM_K:
                if (prev_keycode == CA_Z || prev_keycode == LIR_THM) {
                    dprintln("[TAP_FLOW_CUSTOM] get_flow_tap_term->prev_keycode =  CA_Z or LIR_THM case");
                    return 0;
                } else {
                    return user_config.tapping_term.shift_gqt;
                }

            case LIR_THM:
                dprintln("get_tap_flow triggered, LIR_THM case");
                if  (prev_keycode == LQM_S || prev_keycode == LHM_F) {
                    dprintln("returning gqt for LIR_THM case");
                    return user_config.tapping_term.gqt;
                } else {
                    dprintln("returning 0 TT");
                    return 0;
                }

            case LHM_A:
            case LQM_S:
            case LHM_F:
            case LCM_R:
            case LCM_T:
            case RCM_N:
            case RCM_I:
            case RCM_O:
                dprintln("get_tap_flow triggered, gqt case");
                return user_config.tapping_term.gqt;

            case LCM_S:
            case RCM_E:
                dprintln("get_tap_flow triggered, shift gqt case");
                return user_config.tapping_term.shift_gqt;

            case RHM_SCN:
            case CA_QUOT:
                return 1;

            default:
                dprintln("get_tap_flow triggered, default case");
                return 0;
        }
    }
    return 0;
}

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record,
                      uint16_t other_keycode, keyrecord_t* other_record) {
    // Exceptionally allow some one-handed chords for hotkeys.
    switch (tap_hold_keycode) {
        case SFT_Z:
            if (other_keycode == LHM_F) {
                return true;
            }
            break;
        case LQM_S:
            // Fast "s " rolls nest Space inside S; settle as a tap, never Alt+Space.
            if (other_keycode == LIR_THM) {
                return false;
            }
            break;
    }
    // Otherwise defer to the opposite hands rule.
    return get_chordal_hold_default(tap_hold_record, other_record);
}
