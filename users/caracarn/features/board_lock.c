#include "caracarn.h"
#include "features/board_lock.h"
#include "modules/mwpardue/casemodes/casemodes.h"
#include "modules/mwpardue/super_leader/super_leader.h"

static bool     board_locked = false;
static bool     flashing     = false;
static uint16_t flash_timer  = 0;

bool is_board_locked(void) { return board_locked; }

static void set_board_lock(bool locked) {
    board_locked = locked;
    flashing     = false;
    if (!locked) { return; }
    // Modules see keys before the lock does, so stop any that could still type.
    super_leader_cancel();
    disable_xcase();
    caps_word_off();
    // Releases of held keys are dropped while locked, so let go of everything now.
    clear_oneshot_mods();
    clear_oneshot_locked_mods();
    layer_clear();
    clear_keyboard();
}

// Every key flashes the whole board at the moment it is pressed, so the flash says nothing about the password.
void board_lock_key_pressed(void) {
    if (!board_locked) { return; }
    flashing    = true;
    flash_timer = timer_read();
}

// Letters only. A wrong key starts the word over.
static bool password_typed(uint16_t keycode) {
    static const char password[] = BOARD_LOCK_PASSWORD;
    static uint8_t    position   = 0;

    // A home-row mod counts as its letter, even when held.
    keycode = get_tap_keycode(keycode);
    if (keycode != KC_A + password[position] - 'a') { position = 0; }
    if (keycode == KC_A + password[position] - 'a') { position++; }
    if (password[position] != '\0') { return false; }
    position = 0;
    return true;
}

bool process_board_lock(uint16_t keycode, keyrecord_t *record) {
    if (keycode == BOARD_LOCK || keycode == MAC_LOCK) {
        if (record->event.pressed && !board_locked) {
            if (keycode == MAC_LOCK) {
                clear_mods();
                clear_oneshot_mods();
                clear_oneshot_locked_mods();
                tap_code16(LCG(KC_Q));
            }
            set_board_lock(true);
        }
        return false;
    }
    if (!board_locked) { return true; }
    if (record->event.pressed && password_typed(keycode)) { set_board_lock(false); }
    return false;
}

void board_lock_task(void) {
    uint32_t timeout = user_config.tapping_term.auto_lock * 60000UL;
    if (flashing && timer_elapsed(flash_timer) >= BOARD_LOCK_FLASH_MS) { flashing = false; }
    if (!board_locked && timeout && last_input_activity_elapsed() > timeout) { set_board_lock(true); }
}

void rgb_board_lock(uint8_t led_min, uint8_t led_max) {
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, flashing ? rgb_matrix_get_val() : 0, 0, 0);
    }
}
