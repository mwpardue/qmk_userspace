#include QMK_KEYBOARD_H

#include "eeprom.h"
#include "definitions/layers.h"
#include "definitions/keycodes.h"
#include "caracarn_runtime.h"

void keyboard_post_init_keymap(void);
uint32_t eeconfig_update_user_datablock_handler(const void *data, uint8_t offset, uint8_t size);
uint32_t eeconfig_read_user_datablock_handler(void *data, uint8_t offset, uint8_t size);


#ifdef BOARD_LOCK_ENABLE
    #include "features/board_lock.h"
#endif

#ifdef TAP_DANCE_ENABLE
    #include "features/tapdance.h"
#endif

#ifdef COMBO_ENABLE
    #include "features/combos.h"
#endif






#ifdef SMART_THUMB_KEYS_ENABLE
    #include "features/smart_thumb_keys.h"
#endif

#ifdef SECRETS_ENABLE
    #include "features/secrets.h"
#endif


#ifdef TAPHOLD_ENABLE
    #include "features/taphold.h"
#endif



#ifdef MACRO_ENABLE
    #include "features/macros.h"
#endif

#ifdef DYNAMIC_MACRO_ENABLE
    #include "features/dynamic_macro.h"
#endif




#ifdef SELECT_WORD_ENABLE
    #include "features/select_word.h"
#endif

#ifdef WINDOW_SWAPPER_ENABLE
    #include "features/window_swapper.h"
#endif

#ifdef SHORTCUTS_ENABLE
    #include "features/custom_shortcuts.h"
#endif








void matrix_scan_keymap(void);
