#pragma once

#include <quantum/color.h>

typedef struct PACKED {
    hsv_t primary;
    hsv_t secondary;
} dual_hsv_t;

typedef union {
    uint32_t raw;
    struct {
    // #ifdef COMMUNITY_MODULE_CASE_MODES_ENABLE
        uint8_t xcase_state :8;
        uint16_t llocked :8;
        bool debug_enabled :1;
        bool caps_word_on :1;
    // #endif // COMMUNITY_MODULE_CASE_MODES_ENABLE
        bool write_to_eeprom :1;
        bool dyn_recording :1;
        bool secrets_typing :1;
    } kb;
} user_runtime_state_t;

extern user_runtime_state_t user_runtime_state;

// Whole-board tint set by the host over HID, e.g. for skhd modes. Never saved.
typedef struct {
    bool    on;
    uint8_t hue;
    uint8_t sat;
} hid_light_t;

extern hid_light_t hid_light;

// Describe each term in INFO in tools/voyterm. All in ms, except auto_lock in minutes.
//    field        default
#define TAPPING_TERMS(X)                  \
    X(base,        TAPPING_TERM)          \
    X(modtap,      MODTAP_TAPPING_TERM)   \
    X(shift,       SHIFT_TAPPING_TERM)    \
    X(gqt,         MODTAP_FLOW_TERM)      \
    X(shift_gqt,   HRM_SHIFT_FLOW_TERM)   \
    X(z_flow,      Z_FLOW_TERM)           \
    X(slash_flow,  SLASH_FLOW_TERM)       \
    X(auto_lock,   AUTO_LOCK_MINUTES)

typedef struct {
        struct {
            uint8_t os :8;
        } system;
        struct {
            #define X(name, def) uint16_t name;
            TAPPING_TERMS(X)
            #undef X
        } tapping_term;
} user_config_t;

_Static_assert(sizeof(user_config_t) <= EECONFIG_USER_DATA_SIZE, "User EECONFIG block is not large enough.");

extern user_config_t user_config;


typedef enum {
    OTHER,
    MACOS,
    WINDOWS,
    LINUX
} os_t;

extern os_t os;
