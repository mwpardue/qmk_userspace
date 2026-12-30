#pragma once

#include QMK_KEYBOARD_H
#include "../definitions/keycodes.h"
#include "process_record_result.h"

void clear_locked_and_oneshot_mods(void);
void smart_escape(void);
process_record_result_t process_custom_shortcuts(uint16_t keycode, keyrecord_t *record);
