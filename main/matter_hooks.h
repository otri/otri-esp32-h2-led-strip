#pragma once

#include <stdbool.h>
#include <stdint.h>

void matter_hooks_init(void);
void matter_hooks_set_rgb(uint8_t red, uint8_t green, uint8_t blue);
void matter_hooks_set_brightness(uint8_t brightness);
void matter_hooks_set_power(bool on);
