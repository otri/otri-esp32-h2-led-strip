#include "matter_hooks.h"

#include "esp_log.h"
#include "led_strip_driver.h"

static const char *TAG = "matter_hooks";

void matter_hooks_init(void)
{
    ESP_LOGI(TAG, "Matter hooks initialized (stub)");
}

void matter_hooks_set_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
    ESP_LOGI(TAG, "Matter RGB update (stub): r=%u g=%u b=%u", red, green, blue);
    led_strip_driver_set_rgb(red, green, blue);
}

void matter_hooks_set_brightness(uint8_t brightness)
{
    ESP_LOGI(TAG, "Matter brightness update (stub): %u", brightness);
    led_strip_driver_set_brightness(brightness);
}

void matter_hooks_set_power(bool on)
{
    ESP_LOGI(TAG, "Matter power update (stub): %s", on ? "on" : "off");
    led_strip_driver_set_power(on);
}
