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
#include "freertos/semphr.h"

#define LED_STRIP_LED_NUM 80
#define LED_STRIP_REFRESH_TIMEOUT_MS 100
#define LED_FADE_DURATION_MS 200
#define LED_FADE_STEP_MS 10

static const char *TAG = "led_driver_ws2812";
static bool current_power = false;
static bool desired_power = false;
static uint8_t current_brightness = 0;
static uint32_t current_temp = 0;
static HS_color_t current_HS = {0, 0};
static RGB_color_t current_rgb = {0, 0, 0};
static RGB_color_t start_rgb = {0, 0, 0};
static RGB_color_t target_rgb = {0, 0, 0};
static int fade_progress = 0;
static led_strip_t *strip_handle = NULL;
static SemaphoreHandle_t state_lock = NULL;

static bool rgb_equal(const RGB_color_t *a, const RGB_color_t *b)
{
    return (a->red == b->red) && (a->green == b->green) && (a->blue == b->blue);
}

static esp_err_t led_driver_apply_rgb(led_strip_t *strip, const RGB_color_t *rgb)
{
    if (!strip) {
        ESP_LOGE(TAG, "led driver handle cannot be NULL");
        return ESP_FAIL;
    }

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

static void led_driver_hs_to_rgb(uint8_t brightness, RGB_color_t *rgb)
{
    hsv_to_rgb(current_HS, brightness, rgb);
}

static void led_driver_update_target_locked(const RGB_color_t *new_target)
{
    start_rgb = current_rgb;
    target_rgb = *new_target;
    fade_progress = 0;
}

static void led_driver_fade_task(void *arg)
{
    const int steps = LED_FADE_DURATION_MS / LED_FADE_STEP_MS;
    for (;;) {
        led_strip_t *strip = NULL;
        RGB_color_t next = {0, 0, 0};
        bool do_update = false;
        bool reached = false;
        bool desired_on = false;

        if (state_lock) {
            xSemaphoreTake(state_lock, portMAX_DELAY);
        }

        strip = strip_handle;
        desired_on = desired_power;

        if (strip && !rgb_equal(&current_rgb, &target_rgb)) {
            int local_steps = (steps > 0) ? steps : 1;
            if (fade_progress == 0) {
                start_rgb = current_rgb;
            }
            fade_progress++;
            if (fade_progress > local_steps) {
                fade_progress = local_steps;
            }
            next.red = (uint8_t)(start_rgb.red + ((int)target_rgb.red - start_rgb.red) * fade_progress / local_steps);
            next.green = (uint8_t)(start_rgb.green + ((int)target_rgb.green - start_rgb.green) * fade_progress / local_steps);
            next.blue = (uint8_t)(start_rgb.blue + ((int)target_rgb.blue - start_rgb.blue) * fade_progress / local_steps);
            current_rgb = next;
            do_update = true;
            if (fade_progress >= local_steps) {
                reached = true;
                current_rgb = target_rgb;
            }
        } else {
            fade_progress = 0;
        }

        if (reached) {
            if (!desired_on && rgb_equal(&target_rgb, &(RGB_color_t){0, 0, 0})) {
                current_power = false;
            } else if (desired_on) {
                current_power = true;
            }
        }

        if (state_lock) {
            xSemaphoreGive(state_lock);
        }

        if (do_update && strip) {
            led_driver_apply_rgb(strip, &current_rgb);
        }

        vTaskDelay(pdMS_TO_TICKS(LED_FADE_STEP_MS));
    }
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

    strip_handle = strip;
    current_rgb = (RGB_color_t){0, 0, 0};
    target_rgb = current_rgb;
    start_rgb = current_rgb;
    fade_progress = 0;
    desired_power = false;
    current_power = false;

    if (!state_lock) {
        state_lock = xSemaphoreCreateMutex();
    }
    if (state_lock) {
        xTaskCreate(led_driver_fade_task, "led_fade", 4096, NULL, 5, NULL);
    }

    led_driver_apply_rgb(strip_handle, &current_rgb);
    return (led_driver_handle_t)strip;
}

esp_err_t led_driver_set_power(led_driver_handle_t handle, bool power)
{
    (void)handle;
    if (!state_lock) {
        return ESP_FAIL;
    }

    xSemaphoreTake(state_lock, portMAX_DELAY);
    desired_power = power;
    if (power) {
        current_power = true;
        RGB_color_t target = {0, 0, 0};
        led_driver_hs_to_rgb(current_brightness, &target);
        led_driver_update_target_locked(&target);
    } else {
        RGB_color_t off = {0, 0, 0};
        led_driver_update_target_locked(&off);
    }
    xSemaphoreGive(state_lock);
    return ESP_OK;
}

esp_err_t led_driver_set_brightness(led_driver_handle_t handle, uint8_t brightness)
{
    (void)handle;
    if (brightness != 0) {
        current_brightness = brightness;
    }
    if (!desired_power || !state_lock) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(brightness, &target);
    xSemaphoreTake(state_lock, portMAX_DELAY);
    led_driver_update_target_locked(&target);
    xSemaphoreGive(state_lock);
    return ESP_OK;
}

esp_err_t led_driver_set_hue(led_driver_handle_t handle, uint16_t hue)
{
    (void)handle;
    current_HS.hue = hue;
    if (!desired_power || !state_lock) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    xSemaphoreTake(state_lock, portMAX_DELAY);
    led_driver_update_target_locked(&target);
    xSemaphoreGive(state_lock);
    return ESP_OK;
}

esp_err_t led_driver_set_saturation(led_driver_handle_t handle, uint8_t saturation)
{
    (void)handle;
    current_HS.saturation = saturation;
    if (!desired_power || !state_lock) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    xSemaphoreTake(state_lock, portMAX_DELAY);
    led_driver_update_target_locked(&target);
    xSemaphoreGive(state_lock);
    return ESP_OK;
}

esp_err_t led_driver_set_temperature(led_driver_handle_t handle, uint32_t temperature)
{
    (void)handle;
    current_temp = temperature;
    temp_to_hs(current_temp, &current_HS);
    if (!desired_power || !state_lock) {
        return ESP_OK;
    }
    RGB_color_t target = {0, 0, 0};
    led_driver_hs_to_rgb(current_brightness, &target);
    xSemaphoreTake(state_lock, portMAX_DELAY);
    led_driver_update_target_locked(&target);
    xSemaphoreGive(state_lock);
    return ESP_OK;
}

esp_err_t led_driver_set_xy(led_driver_handle_t handle, uint16_t x, uint16_t y)
{
    (void)handle;
    if (!desired_power || !state_lock) {
        return ESP_OK;
    }
    XY_color_t xy_color = {x, y};
    RGB_color_t target = {0, 0, 0};
    xy_to_rgb(xy_color, current_brightness, &target);
    xSemaphoreTake(state_lock, portMAX_DELAY);
    led_driver_update_target_locked(&target);
    xSemaphoreGive(state_lock);
    return ESP_OK;
}
