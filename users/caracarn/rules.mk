SRC += caracarn.c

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

RAW_ENABLE ?= no
ifeq ($(strip $(RAW_ENABLE)), yes)
    SRC += $(USER_PATH)/features/hid.c
    SRC += $(USER_PATH)/features/hid_rgb.c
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

TAPHOLD_ENABLE ?= no
ifeq ($(strip $(TAPHOLD_ENABLE)), yes)
    SRC += $(USER_PATH)/features/taphold.c
    OPT_DEFS += -DTAPHOLD_ENABLE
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
