#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

esp_err_t led_strip_driver_init(void);
void led_strip_driver_set_rgb(uint8_t red, uint8_t green, uint8_t blue);
void led_strip_driver_set_brightness(uint8_t brightness);
void led_strip_driver_set_power(bool on);
void led_strip_driver_clear(void);
void led_strip_driver_run_test_patterns(void);
