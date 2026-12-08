#include    "freertos/FreeRTOS.h"
#include    "freertos/task.h"
#include    "esp_log.h"
#include    "bsp.h"
#include    "led.h"
#include    "display.h"
#include    "aquarium.h"

static const char *TAG = "疯狂水世界";

void app_main(void)
{
    ESP_ERROR_CHECK(bsp_init());
    ESP_ERROR_CHECK(led_init());
    ESP_ERROR_CHECK(display_154lcd_init());

    display_154lcd_backlight(100);

    ESP_LOGI(TAG, "启动！");

    ESP_ERROR_CHECK(led_start());
    ESP_ERROR_CHECK(aquarium_start());
}
