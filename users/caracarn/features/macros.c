#include QMK_KEYBOARD_H

#include "macros.h"

process_record_result_t process_macros(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {

            // Standalone accent characters

        }
    }

    return PROCESS_RECORD_CONTINUE;
}
