#include "caracarn.h"
#include "features/hid_rgb.h"

// Same order as RGB_FIELDS in tools/voyterm
enum { HID_RGB_POWER, HID_RGB_EFFECT, HID_RGB_HUE, HID_RGB_SAT, HID_RGB_VAL, HID_RGB_SPEED };

static bool hid_rgb_power(bool on) {
    rgb_matrix_set_flags_noeeprom(LED_FLAG_ALL);
    if (on) {
        rgb_matrix_enable_noeeprom();
    } else {
        rgb_matrix_disable_noeeprom();
    }
    return true;
}

static bool hid_rgb_field(uint8_t field, uint8_t value) {
    hsv_t hsv = rgb_matrix_get_hsv();
    switch (field) {
        case HID_RGB_EFFECT:
            if (value < 1 || value >= RGB_MATRIX_EFFECT_MAX) { return false; }
            rgb_matrix_mode_noeeprom(value);
            return true;
        case HID_RGB_HUE: rgb_matrix_sethsv_noeeprom(value, hsv.s, hsv.v); return true;
        case HID_RGB_SAT: rgb_matrix_sethsv_noeeprom(hsv.h, value, hsv.v); return true;
        case HID_RGB_VAL: rgb_matrix_sethsv_noeeprom(hsv.h, hsv.s, value); return true;
        case HID_RGB_SPEED: rgb_matrix_set_speed_noeeprom(value); return true;
    }
    return false;
}

bool hid_rgb_set(uint8_t field, uint16_t value) {
    if (value > UINT8_MAX) { return false; }
    if (field == HID_RGB_POWER) { return hid_rgb_power(value); }
    // QMK ignores changes while RGB is off.
    bool enabled             = rgb_matrix_config.enable;
    rgb_matrix_config.enable = true;
    bool ok                  = hid_rgb_field(field, value);
    rgb_matrix_config.enable = enabled;
    return ok;
}

// Reply: power, effect, hue, sat, val, speed, effect count
void hid_rgb_state(uint8_t *reply) {
    hsv_t hsv = rgb_matrix_get_hsv();
    reply[3]  = rgb_matrix_is_enabled() && rgb_matrix_get_flags() != LED_FLAG_NONE;
    reply[4]  = rgb_matrix_get_mode();
    reply[5]  = hsv.h;
    reply[6]  = hsv.s;
    reply[7]  = hsv.v;
    reply[8]  = rgb_matrix_get_speed();
    reply[9]  = RGB_MATRIX_EFFECT_MAX;
}

// Reply: effect name
bool hid_rgb_name(uint8_t effect, uint8_t *reply) {
    if (effect < 1 || effect >= RGB_MATRIX_EFFECT_MAX) { return false; }
    strncpy((char *)&reply[3], rgb_matrix_get_mode_name(effect), HID_REPORT_SIZE - 4);
    return true;
}
