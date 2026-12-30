#pragma once

#include QMK_KEYBOARD_H
#include "../definitions/keycodes.h"
#include "process_record_result.h"
#include "smart_thumb_keys.h"

        bool should_send_ctrl(bool isWindowsOrLinux, bool isOneShotShift);

void smart_escape(void);
void clear_locked_and_oneshot_mods(void);
process_record_result_t process_custom_shortcuts(uint16_t keycode, keyrecord_t *record);
