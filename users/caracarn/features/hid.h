#pragma once

#include "quantum.h"

#define HID_REPORT_SIZE 32

// Whole-board tint set by the host over HID, e.g. for skhd modes. Never saved.
typedef struct {
    bool    on;
    uint8_t hue;
    uint8_t sat;
} hid_light_t;

extern hid_light_t hid_light;

void hid_task(void);
