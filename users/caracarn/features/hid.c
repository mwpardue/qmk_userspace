#include "caracarn.h"
#include "features/hid_rgb.h"
#include "raw_hid.h"

hid_light_t hid_light;

static bool     hid_boot_pending = false;
static uint16_t hid_boot_timer   = 0;

// Commands for tools/voyterm. Anything on the host can send these, so never expose secrets here.
enum { HID_TERM_GET = 1, HID_TERM_SET, HID_SAVE, HID_TERM_RESET, HID_RGB_GET, HID_RGB_SET, HID_RGB_NAME, HID_BOOT, HID_LIGHT };
#define HID_MAGIC 0x54
#define HID_BOOT_KEY 0xB007
#define TERM_MAX 500

static const char *const term_names[] = {
    #define X(name, def) #name,
    TAPPING_TERMS(X)
    #undef X
};
static const uint16_t term_defaults[] = {
    #define X(name, def) (def),
    TAPPING_TERMS(X)
    #undef X
};

// Reply: value, default, count, name
static bool hid_terms(uint8_t command, uint8_t i, uint16_t value, uint8_t *reply) {
    if (i >= ARRAY_SIZE(term_names)) { return false; }
    uint16_t *terms = (uint16_t *)&user_config.tapping_term;
    if (command == HID_TERM_SET && value <= TERM_MAX) { terms[i] = value; }
    if (command == HID_TERM_RESET) { terms[i] = term_defaults[i]; }
    g_tapping_term = user_config.tapping_term.base;

    reply[3] = terms[i] & 0xFF;
    reply[4] = terms[i] >> 8;
    reply[5] = term_defaults[i] & 0xFF;
    reply[6] = term_defaults[i] >> 8;
    reply[7] = ARRAY_SIZE(term_names);
    strncpy((char *)&reply[8], term_names[i], HID_REPORT_SIZE - 9);
    return true;
}

// Request: magic, command, index, value (little endian). Bad requests get no reply.
void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (data[0] != HID_MAGIC) { return; }
    uint8_t  command           = data[1];
    uint8_t  index             = data[2];
    uint16_t value             = data[3] | (data[4] << 8);
    uint8_t  reply[HID_REPORT_SIZE] = {HID_MAGIC, command, index};

    switch (command) {
        case HID_TERM_GET:
        case HID_TERM_SET:
        case HID_TERM_RESET:
            if (!hid_terms(command, index, value, reply)) { return; }
            break;
        case HID_SAVE:
            eeconfig_update_user_datablock(&user_config, 0, sizeof(user_config));
            // Any saving setter writes the whole RGB config.
            rgb_matrix_set_speed(rgb_matrix_get_speed());
            break;
        case HID_RGB_SET:
            if (!hid_rgb_set(index, value)) { return; }
            hid_rgb_state(reply);
            break;
        case HID_RGB_GET:
            hid_rgb_state(reply);
            break;
        case HID_RGB_NAME:
            if (!hid_rgb_name(index, reply)) { return; }
            break;
        case HID_LIGHT:
            hid_light = (hid_light_t){.on = index, .hue = data[3], .sat = data[4]};
            break;
        case HID_BOOT:
            if (value != HID_BOOT_KEY) { return; }
            hid_boot_timer   = timer_read();
            hid_boot_pending = true;
            break;
        default:
            return;
    }
    raw_hid_send(reply, sizeof(reply));
}

void hid_task(void) {
    // Give the HID reply time to reach the host first.
    if (hid_boot_pending && timer_elapsed(hid_boot_timer) > 100) { reset_keyboard(); }
}
