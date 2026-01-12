#include "led_strip_driver.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip.h"

#define LED_STRIP_GPIO 8
#define LED_STRIP_LED_NUM 80
#define LED_STRIP_RMT_RES_HZ 10000000

static const char *TAG = "ledstrip";

typedef struct {
    led_strip_handle_t strip;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t brightness;
    bool power_on;
} led_strip_driver_state_t;

static led_strip_driver_state_t s_state = {
    .strip = NULL,
    .red = 255,
    .green = 255,
    .blue = 255,
    .brightness = 255,
    .power_on = true,
};

static void led_strip_driver_apply(void)
{
    if (s_state.strip == NULL) {
        return;
    }

    uint8_t red = s_state.red;
    uint8_t green = s_state.green;
    uint8_t blue = s_state.blue;
    if (!s_state.power_on) {
        red = 0;
        green = 0;
        blue = 0;
    } else if (s_state.brightness < 255) {
        red = (uint8_t)((red * s_state.brightness) / 255);
        green = (uint8_t)((green * s_state.brightness) / 255);
        blue = (uint8_t)((blue * s_state.brightness) / 255);
    }

    for (int i = 0; i < LED_STRIP_LED_NUM; i++) {
        led_strip_set_pixel(s_state.strip, i, red, green, blue);
    }
    led_strip_refresh(s_state.strip);
}

esp_err_t led_strip_driver_init(void)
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

    esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &s_state.strip);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to init led strip: %s", esp_err_to_name(err));
        return err;
    }

    led_strip_driver_apply();
    ESP_LOGI(TAG, "LED strip initialized on GPIO %d with %d LEDs", LED_STRIP_GPIO, LED_STRIP_LED_NUM);
    return ESP_OK;
}

void led_strip_driver_set_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
    s_state.red = red;
    s_state.green = green;
    s_state.blue = blue;
    led_strip_driver_apply();
}

void led_strip_driver_set_brightness(uint8_t brightness)
{
    s_state.brightness = brightness;
    led_strip_driver_apply();
}

void led_strip_driver_set_power(bool on)
{
    s_state.power_on = on;
    led_strip_driver_apply();
}

void led_strip_driver_clear(void)
{
    if (s_state.strip == NULL) {
        return;
    }
    led_strip_clear(s_state.strip);
}

static void led_strip_driver_chase(uint8_t red, uint8_t green, uint8_t blue, int delay_ms)
{
    if (s_state.strip == NULL) {
        return;
    }

    for (int i = 0; i < LED_STRIP_LED_NUM; i++) {
        led_strip_clear(s_state.strip);
        led_strip_set_pixel(s_state.strip, i, red, green, blue);
        led_strip_refresh(s_state.strip);
        vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
}

static void led_strip_driver_brightness_test(uint8_t red, uint8_t green, uint8_t blue)
{
    if (s_state.strip == NULL) {
        return;
    }

    for (int level = 0; level <= 255; level += 5) {
        led_strip_driver_set_rgb((uint8_t)((red * level) / 255),
                                 (uint8_t)((green * level) / 255),
                                 (uint8_t)((blue * level) / 255));
        vTaskDelay(pdMS_TO_TICKS(30));
    }
    for (int level = 255; level >= 0; level -= 5) {
        led_strip_driver_set_rgb((uint8_t)((red * level) / 255),
                                 (uint8_t)((green * level) / 255),
                                 (uint8_t)((blue * level) / 255));
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

void led_strip_driver_run_test_patterns(void)
{
    led_strip_driver_set_rgb(255, 0, 0);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_driver_set_rgb(0, 255, 0);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_driver_set_rgb(0, 0, 255);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_driver_set_rgb(255, 255, 255);
    vTaskDelay(pdMS_TO_TICKS(500));
    led_strip_driver_clear();

    led_strip_driver_chase(255, 64, 0, 25);
    led_strip_driver_chase(0, 64, 255, 25);

    led_strip_driver_brightness_test(255, 255, 255);
    led_strip_driver_clear();
}
