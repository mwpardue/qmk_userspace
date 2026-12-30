#pragma once

#include QMK_KEYBOARD_H

bool is_board_locked(void);
bool process_board_lock(uint16_t keycode, keyrecord_t *record);
void board_lock_key_pressed(void);
void board_lock_task(void);
void rgb_board_lock(uint8_t led_min, uint8_t led_max);
