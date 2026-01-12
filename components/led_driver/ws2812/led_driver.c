// Copyright 2021 Espressif Systems (Shanghai) CO LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License

#include <color_format.h>
#include <driver/rmt.h>
#include <esp_log.h>
#include <led_strip.h>
#include <led_driver.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_STRIP_LED_NUM 80
#define LED_STRIP_REFRESH_TIMEOUT_MS 100
#define LED_FADE_DURATION_MS 200
#define LED_FADE_STEP_MS 10

static const char *TAG = "led_driver_ws2812";
static bool current_power = false;
static uint8_t current_brightness = 0;
static uint32_t current_temp = 0;
static HS_color_t current_HS = {0, 0};
static RGB_color_t current_rgb = {0, 0, 0};

static esp_err_t led_driver_apply_rgb(led_driver_handle_t handle, const RGB_color_t *rgb)
{
    if (!handle) {
        ESP_LOGE(TAG, "led driver handle cannot be NULL");
        return ESP_FAIL;
    }

    led_strip_t *strip = (led_strip_t *)handle;
    for (int i = 0; i < LED_STRIP_LED_NUM; i++) {
        esp_err_t err = strip->set_pixel(strip, i, rgb->red, rgb->green, rgb->blue);
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "strip_set_pixel failed");
            return err;
        }
    }

    esp_err_t err = strip->refresh(strip, LED_STRIP_REFRESH_TIMEOUT_MS);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "strip_refresh failed");
    }
    return err;
}

static esp_err_t led_driver_fade_to_rgb(led_driver_handle_t handle, const RGB_color_t *target)
{
    int steps = LED_FADE_DURATION_MS / LED_FADE_STEP_MS;
    if (steps <= 0) {
        current_rgb = *target;
        return led_driver_apply_rgb(handle, target);
    }

    RGB_color_t start = current_rgb;
    esp_err_t err = ESP_OK;
    for (int step = 1; step <= steps; step++) {
        RGB_color_t blended = {
            .red = (uint8_t)(start.red + ((int)target->red - start.red) * step / steps),
            .green = (uint8_t)(start.green + ((int)target->green - start.green) * step / steps),
            .blue = (uint8_t)(start.blue + ((int)target->blue - start.blue) * step / steps),
        };
        err = led_driver_apply_rgb(handle, &blended);
        if (err != ESP_OK) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(LED_FADE_STEP_MS));
    }

    current_rgb = *target;
    return err;
}

static void led_driver_hs_to_rgb(uint8_t brightness, RGB_color_t *rgb)
{
    hsv_to_rgb(current_HS, brightness, rgb);
}

led_driver_handle_t led_driver_init(led_driver_config_t *config)
{
    ESP_LOGI(TAG, "Initializing light driver");
    esp_err_t err = ESP_OK;
    rmt_config_t rmt_cfg = RMT_DEFAULT_CONFIG_TX(config->gpio, config->channel);
    rmt_cfg.clk_div = 2;
    err = rmt_config(&rmt_cfg);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "rmt_cfg failed");
        return NULL;
    }
    err = rmt_driver_install(rmt_cfg.channel, 0, 0);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "rmt_driver_install failed");
        return NULL;
    }

    led_strip_config_t strip_config = LED_STRIP_DEFAULT_CONFIG(LED_STRIP_LED_NUM, (led_strip_dev_t)rmt_cfg.channel);
    led_strip_t *strip = led_strip_new_rmt_ws2812(&strip_config);
    if (!strip) {
        ESP_LOGE(TAG, "WS2812 driver install failed");
        return NULL;
    }
    current_rgb = (RGB_color_t){0, 0, 0};
    return (led_driver_handle_t)strip;
}

esp_err_t led_driver_set_power(led_driver_handle_t handle, bool power)
{
    if (power == current_power) {
        return ESP_OK;
    }

    if (power) {
        current_power = true;
        RGB_color_t target = {0, 0, 0};
        led_driver_hs_to_rgb(current_brightness, &target);
        current_rgb = (RGB_color_t){0, 0, 0};
        return led_driver_fade_to_rgb(handle, &target);
    }

    RGB_color_t off = {0, 0, 0};
    esp_err_t err = led_driver_fade_to_rgb(handle, &off);
    current_power = false;
    return err;
}

esp_err_t led_driver_set_brightness(led_driver_handle_t handle, uint8_t brightness)
{
    if (brightness != 0) {
        current_brightness = brightness;
    }
    if (!current_power) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(brightness, &target);
    return led_driver_fade_to_rgb(handle, &target);
}

esp_err_t led_driver_set_hue(led_driver_handle_t handle, uint16_t hue)
{
    current_HS.hue = hue;
    if (!current_power) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    return led_driver_fade_to_rgb(handle, &target);
}

esp_err_t led_driver_set_saturation(led_driver_handle_t handle, uint8_t saturation)
{
    current_HS.saturation = saturation;
    if (!current_power) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    return led_driver_fade_to_rgb(handle, &target);
}

esp_err_t led_driver_set_temperature(led_driver_handle_t handle, uint32_t temperature)
{
    current_temp = temperature;
    temp_to_hs(current_temp, &current_HS);
    if (!current_power) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    return led_driver_fade_to_rgb(handle, &target);
}

esp_err_t led_driver_set_xy(led_driver_handle_t handle, uint16_t x, uint16_t y)
{
    if (!current_power) {
        return ESP_OK;
    }
    XY_color_t xy_color = {x, y};
    RGB_color_t target = {0, 0, 0};
    xy_to_rgb(xy_color, current_brightness, &target);
    return led_driver_fade_to_rgb(handle, &target);
}
