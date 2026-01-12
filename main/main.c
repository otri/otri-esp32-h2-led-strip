#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "led_strip_driver.h"
#include "matter_hooks.h"

static const char *TAG = "ledstrip";

void app_main(void)
{
    if (led_strip_driver_init() != ESP_OK) {
        ESP_LOGE(TAG, "LED strip init failed");
        return;
    }

    matter_hooks_init();

    while (true) {
        led_strip_driver_run_test_patterns();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
