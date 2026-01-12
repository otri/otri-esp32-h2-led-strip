#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip.h"

#define LED_STRIP_GPIO 8
#define LED_STRIP_LED_NUM 80
#define LED_STRIP_RMT_RES_HZ 10000000

static const char *TAG = "ledstrip";

static led_strip_handle_t led_strip_init(void)
{
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_STRIP_GPIO,
        .max_leds = LED_STRIP_LED_NUM,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags = {
            .invert_out = false,
        },
    };
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .mem_block_symbols = 64,
        .flags = {
            .with_dma = false,
        },
    };

    led_strip_handle_t strip = NULL;
    esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to init led strip: %s", esp_err_to_name(err));
        return NULL;
    }

    return strip;
}

static void led_strip_set_all(led_strip_handle_t strip, uint8_t red, uint8_t green, uint8_t blue)
{
    for (int i = 0; i < LED_STRIP_LED_NUM; i++) {
        led_strip_set_pixel(strip, i, red, green, blue);
    }
    led_strip_refresh(strip);
}

static void led_strip_chase(led_strip_handle_t strip, uint8_t red, uint8_t green, uint8_t blue, int delay_ms)
{
    for (int i = 0; i < LED_STRIP_LED_NUM; i++) {
        led_strip_clear(strip);
        led_strip_set_pixel(strip, i, red, green, blue);
        led_strip_refresh(strip);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
}

static void led_strip_brightness_test(led_strip_handle_t strip, uint8_t red, uint8_t green, uint8_t blue)
{
    for (int level = 0; level <= 255; level += 5) {
        uint8_t r = (uint8_t)((red * level) / 255);
        uint8_t g = (uint8_t)((green * level) / 255);
        uint8_t b = (uint8_t)((blue * level) / 255);
        led_strip_set_all(strip, r, g, b);
        vTaskDelay(pdMS_TO_TICKS(30));
    }
    for (int level = 255; level >= 0; level -= 5) {
        uint8_t r = (uint8_t)((red * level) / 255);
        uint8_t g = (uint8_t)((green * level) / 255);
        uint8_t b = (uint8_t)((blue * level) / 255);
        led_strip_set_all(strip, r, g, b);
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

static void run_test_patterns(led_strip_handle_t strip)
{
    led_strip_set_all(strip, 255, 0, 0);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_set_all(strip, 0, 255, 0);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_set_all(strip, 0, 0, 255);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_set_all(strip, 255, 255, 255);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_clear(strip);

    led_strip_chase(strip, 255, 64, 0, 25);
    led_strip_chase(strip, 0, 64, 255, 25);

    led_strip_brightness_test(strip, 255, 255, 255);
    led_strip_clear(strip);
}

void app_main(void)
{
    led_strip_handle_t strip = led_strip_init();
    if (strip == NULL) {
        ESP_LOGE(TAG, "LED strip init failed");
        return;
    }

    ESP_LOGI(TAG, "LED strip initialized on GPIO %d with %d LEDs", LED_STRIP_GPIO, LED_STRIP_LED_NUM);

    while (true) {
        run_test_patterns(strip);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
