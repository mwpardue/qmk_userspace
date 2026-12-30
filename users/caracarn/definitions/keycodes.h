#pragma once

#include "layers.h"

// Custom keycodes

enum {
    CUSTOM_KEYCODE_START = QK_USER,

#ifdef SECRETS_ENABLE
    KC_SECRET_1,
    KC_SECRET_2,
    KC_SECRET_3,
    KC_SECRET_4,
    KC_SECRET_5,
    KC_SECRET_6,
    KC_SECRET_7,
    KC_SECRET_8,
    KC_SECRET_9,
    KC_SECRET_10,
    KC_SECRET_11,
    KC_SECRET_12,
    KC_SECRET_13,
    KC_SECRET_14,
    KC_SECRET_15,
    KC_SECRET_16,
    KC_SECRET_17,
    KC_SECRET_18,
    KC_SECRET_19,
    KC_SECRET_20,
#endif

#ifdef SHORTCUTS_ENABLE
    DF_LAYR, DF_LYR1, DF_LYR2, DF_LYR3, DF_LYR4,
    SM_ESC, SM_SWIT, ADJ_LYR, ADJ_EXT,
    TIPS, SM_ANON, M_EXIT, HTTPS, GH_PR, GH_IS,
#endif

#ifdef COMBO_ENABLE
    SM_LOGN,
#endif

#ifdef RGB_MATRIX_ENABLE
    TB_MENU, MENU_AD, MENU_MD, MENU_MU, MENU_AU, RGB_SLD, RGB_REC,
#endif

#ifdef BOARD_LOCK_ENABLE
    BOARD_LOCK, MAC_LOCK,
#endif

    CUSTOM_KEYCODE_END
};

// Left thumb keys

    // Left Inner Thumb Keys
    #define LIL_THM LT(_NAVIGATION, KC_BSPC)

    // Left Outer Thumb Keys
    #define LOL_THM LT(_NUMPAD, KC_ENTER)

// Right thumb keys

    // Right Inner Thumb Keys
    #define LIR_THM LT(_SYMBOL, KC_SPACE)

    // Right Outer Thumb Keys

// Typing Layer Keys
#define SFT_Z LSFT_T(KC_Z)
#define SFT_QUE RSFT_T(KC_SLSH)
#define CA_Z LCA_T(KC_Z)
#define CA_TAB LCA_T(KC_TAB)
#define CA_X LCA_T(KC_X)
#define CA_DOT LCA_T(KC_DOT)
#define CA_QUOT RCA_T(KC_QUOT)

// Mod-taps (QWERTY)

// Left Hand
#define LHM_A LCTL_T(KC_A)
#define LQM_S LALT_T(KC_S)
#define LHM_D LSFT_T(KC_D)
#define LHM_F LGUI_T(KC_F)
#define LCM_R LALT_T(KC_R)
#define LCM_S LSFT_T(KC_S)
#define LCM_T LGUI_T(KC_T)
#define VIM_X LT(_VIM, KC_X)

// Right Hand
#define RHM_SCN RCTL_T(KC_SCLN)
#define RHM_L   RALT_T(KC_L)
#define RHM_K   RSFT_T(KC_K)
#define RHM_J   RGUI_T(KC_J)
#define RCM_N   RGUI_T(KC_N)
#define RCM_E   RSFT_T(KC_E)
#define RCM_I   RALT_T(KC_I)
#define RCM_O   RCTL_T(KC_O)

// One-shot mods

#define OSMLSFT OSM(MOD_LSFT)
#define OSMLCTL OSM(MOD_LCTL)
#define OSMLALT OSM(MOD_LALT)
#define OSMLGUI OSM(MOD_LGUI)

// Layer-taps

#define MON_L LCTL(LALT(KC_H))
#define MON_R LCTL(LALT(KC_L))
#define MON_U LCTL(LALT(KC_K))
#define SS_WIN LCMD(LSFT(KC_5))
#define APP_L LGUI(LALT(KC_H))
#define APP_R LGUI(LALT(KC_L))
#define TAB_UP LALT(KC_UP)
#define TAB_DWN LALT(KC_DOWN)
#define TOBAS TO(_BASE)
#define TOHEX TO(_HEX)
#define TOFUN TO(_FUNCTION)
#define TGFUN TG(_FUNCTION)
#define TGHEX TG(_HEX)
#define CAD LCTL(LALT(KC_DELETE))
#define MEH_BSL MEH_T(KC_BSLS)
#define GUI_RET GUI_T(KC_ENTER)
#define MEH_LDR MEH_T(KC_F14)
#define CTL_TAB LCTL_T(KC_TAB)
#define CTL_QUO RCTL_T(KC_QUOT)
#define SM_GRV LSFT(KC_GRV)
#define VIM_RET LT(_VIM, KC_ENTER)
#define CTL_AT LCTL_T(KC_AT)
#define ALT_BSL LALT_T(KC_BSLS)
#define GUI_BSL LGUI_T(KC_BSLS)
#define SFT_LPR LSFT_T(KC_LPRN)
#define GUI_RPR LGUI_T(KC_RPRN)
