#include "caracarn.h"
#include "features/tapdance.h"
#include "modules/mwpardue/casemodes/casemodes.h"

#include "caracarn_runtime.h"

user_config_t user_config;

user_runtime_state_t user_runtime_state;
extern bool is_launching;

uint32_t eeconfig_update_user_datablock_handler(const void *data, uint8_t offset, uint8_t size) {
    eeconfig_update_user_datablock(data, offset, size);
    return 0;
}

uint32_t eeconfig_read_user_datablock_handler(void *data, uint8_t offset, uint8_t size) {
    eeconfig_read_user_datablock(data, offset, size);
    return 0;
}

void keyboard_pre_init_user(void) {
  eeconfig_read_user_datablock_handler(&user_config, 0, sizeof(user_config));
}

void keyboard_post_init_user(void) {
    dprintln("keyboard_post_init_user");
    if (!eeconfig_is_user_datablock_valid()) { eeconfig_init_user(); }
    g_tapping_term = user_config.tapping_term.base;

    // The Voyager turns RGB on at every boot, so turn it back off if that is how it was saved.
    rgb_config_t saved;
    eeconfig_read_rgb_matrix(&saved);
    if (!saved.enable) { rgb_matrix_disable_noeeprom(); }
}

bool layer_lock_set_user(layer_state_t locked_layers) {

    if (locked_layers != 0) {
        STATUS_LED_1(true);
        STATUS_LED_2(true);
        STATUS_LED_3(true);
        STATUS_LED_4(true);
    } else {
        STATUS_LED_1(false);
        STATUS_LED_2(false);
        STATUS_LED_3(false);
        STATUS_LED_4(false);
    }

    return true;
}

void eeconfig_init_user(void) {
    memset(&user_config, 0, sizeof(user_config_t));
    user_config.system.os = MACOS;
    #define X(name, def) user_config.tapping_term.name = (def);
    TAPPING_TERMS(X)
    #undef X
    eeconfig_update_user_datablock_handler(&user_config, 0, sizeof(user_config));
}

void matrix_scan_user(void) {
#ifdef BOARD_LOCK_ENABLE
    board_lock_task();
#endif
}

// Process record

#ifdef DYNAMIC_MACRO_ENABLE
bool dynamic_macro_record_start_user(int8_t direction) {
    user_runtime_state.kb.dyn_recording = true;
    return true;
}

bool dynamic_macro_record_end_user(int8_t direction) {
    user_runtime_state.kb.dyn_recording = false;
    return true;
}
#endif

// Debug logging
#if !defined(NO_DEBUG) && defined(COMMUNITY_MODULE_KEYCODE_STRING_ENABLE)
#pragma message "dlog_record: enabled"

static void dlog_record(uint16_t keycode, keyrecord_t* record) {
  if (!debug_enable) { return; }
  uint8_t layer = read_source_layers_cache(record->event.key);
  bool is_tap_hold = IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode);
  xprintf("L%-2u ", layer);  // Log the layer.
  if (IS_COMBOEVENT(record->event)) {  // Combos don't have a position.
    xprintf("combo   ");
  } else {  // Log the "(row,col)" position.
    xprintf("(%2u,%2u) ", record->event.key.row, record->event.key.col);
  }
  xprintf("%-4s %-7s %s\n",  // "(tap|hold) (press|release) <keycode>".
      is_tap_hold ? (record->tap.count ? "tap" : "hold") : "",
      record->event.pressed ? "press" : "release",
      get_keycode_string(keycode));
}
#else
#pragma message "dlog_record: disabled"
#define dlog_record(keycode, record)
#endif  // !defined(NO_DEBUG) && defined(COMMUNITY_MODULE_KEYCODE_STRING_ENABLE)

// Super Leader Callbacks
void super_leader_start_user(void) {
    dprintln("super_leader_start_user");
    STATUS_LED_1(true);
    STATUS_LED_2(true);
}

void super_leader_end_user(bool successful_match) {
    dprintln("super_leader_end_user");
    STATUS_LED_1(false);
    STATUS_LED_2(false);
}
// End Super Leader Callbacks

static void status_leds_task(void) {
    if (is_launching) {
        return;
    }
    STATUS_LED_4(is_caps_word_on() || host_keyboard_led_state().caps_lock);
    #ifdef DYNAMIC_MACRO_ENABLE
        if (user_runtime_state.kb.dyn_recording) {
            return;
        }
    #endif
    STATUS_LED_3(is_xcase());
}

// Begin main user loop
#ifdef BOARD_LOCK_ENABLE
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) { board_lock_key_pressed(); }
    return true;
}
#endif

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

dlog_record(keycode, record);

#ifdef BOARD_LOCK_ENABLE
    // First, so nothing below sees a key press while locked.
    if (!process_board_lock(keycode, record)) { return false; }
#endif

#ifdef COMBO_ENABLE

    // Process combos
    switch (process_combos(keycode, record)) {
        case PROCESS_RECORD_RETURN_TRUE:
            return true;
        case PROCESS_RECORD_RETURN_FALSE:
            return false;
        default:
            break;
    };
#endif

#ifdef SHORTCUTS_ENABLE
    // Process custom_shortcuts
    switch (process_custom_shortcuts(keycode, record)) {
        case PROCESS_RECORD_RETURN_TRUE:
            return true;
        case PROCESS_RECORD_RETURN_FALSE:
            return false;
        default:
            break;
    };
#endif

#ifdef SECRETS_ENABLE
    // Process secrets
     switch (process_secrets(keycode, record)) {
        case PROCESS_RECORD_RETURN_TRUE:
            return true;
        case PROCESS_RECORD_RETURN_FALSE:
            return false;
        default:
            break;
    };
#endif

  // If console is enabled, it will print the matrix position and status of each key pressed
#ifdef CONSOLE_ENABLE
    if (debug_enable) {
    uprintf("KL: kc: %u, col: %u, row: %u, pressed: %u\n", keycode, record->event.key.col, record->event.key.row, record->event.pressed);
    };
#endif
    return true;
}

// Tap-hold configuration

#ifdef TAPHOLD_ENABLE
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return get_hold_on_other_key_press_result(keycode);
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return get_quick_tap_term_result(keycode);
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return get_permissive_hold_result(keycode);
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return get_tapping_term_result(keycode);
}
#endif

void housekeeping_task_user(void) {
#ifdef RAW_ENABLE
    hid_task();
#endif
    status_leds_task();
}
