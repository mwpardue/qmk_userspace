SRC += caracarn.c
SRC += definitions/keycodes.c

SECRETS_ENABLE ?= no
ifeq ($(strip $(SECRETS_ENABLE)), yes)
    SRC += $(USER_PATH)/features/secrets.c
    OPT_DEFS += -DSECRETS_ENABLE
endif

BOARD_LOCK_ENABLE ?= no
ifeq ($(strip $(BOARD_LOCK_ENABLE)), yes)
    SRC += $(USER_PATH)/features/board_lock.c
    OPT_DEFS += -DBOARD_LOCK_ENABLE
endif

COMBO_ENABLE ?= no
ifeq ($(strip $(COMBO_ENABLE)), yes)
    SRC += $(USER_PATH)/features/combos.c
    OPT_DEFS += -DCOMBO_ENABLE
endif

TAP_DANCE_ENABLE ?= no
ifeq ($(strip $(TAP_DANCE_ENABLE)), yes)
    SRC += $(USER_PATH)/features/tapdance.c
    OPT_DEFS += -DTAP_DANCE_ENABLE
endif

SMART_THUMB_KEYS_ENABLE ?= no
ifeq ($(strip $(SMART_THUMB_KEYS_ENABLE)), yes)
    SRC += $(USER_PATH)/features/smart_thumb_keys.c
    OPT_DEFS += -DSMART_THUMB_KEYS_ENABLE
endif

TAPHOLD_ENABLE ?= no
ifeq ($(strip $(TAPHOLD_ENABLE)), yes)
    SRC += $(USER_PATH)/features/taphold.c
    OPT_DEFS += -DTAPHOLD_ENABLE
endif

MACRO_ENABLE ?= no
ifeq ($(strip $(MACRO_ENABLE)), yes)
    SRC += $(USER_PATH)/features/macros.c
    OPT_DEFS += -DMACRO_ENABLE
endif

DYNAMIC_MACRO_ENABLE ?= no
ifeq ($(strip $(DYNAMIC_MACRO_ENABLE)), yes)
    SRC += $(USER_PATH)/features/dynamic_macro.c
    OPT_DEFS += -DDYNAMIC_MACRO_ENABLE
endif

SELECT_WORD_ENABLE ?= no
ifeq ($(strip $(SELECT_WORD_ENABLE)), yes)
    SRC += $(USER_PATH)/features/select_word.c
    OPT_DEFS += -DSELECT_WORD_ENABLE
endif

WINDOW_SWAPPER_ENABLE ?= no
ifeq ($(strip $(WINDOW_SWAPPER_ENABLE)), yes)
    SRC += $(USER_PATH)/features/window_swapper.c
    OPT_DEFS += -DWINDOW_SWAPPER_ENABLE
endif

SHORTCUTS_ENABLE ?= no
ifeq ($(strip $(SHORTCUTS_ENABLE)), yes)
    SRC += $(USER_PATH)/features/custom_shortcuts.c
    OPT_DEFS += -DSHORTCUTS_ENABLE
endif

RGB_MATRIX_CUSTOM ?= no
ifeq ($(strip $(RGB_MATRIX_CUSTOM)), yes)
    SRC += $(USER_PATH)/features/rgb_matrix_custom.c
    OPT_DEFS += -DRGB_MATRIX_CUSTOM_ENABLED
endif
