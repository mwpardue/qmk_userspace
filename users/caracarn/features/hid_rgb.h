#pragma once

#include "quantum.h"

bool hid_rgb_set(uint8_t field, uint16_t value);
void hid_rgb_state(uint8_t *reply);
bool hid_rgb_name(uint8_t effect, uint8_t *reply);
