#include "led.h"
#include "bsp.h"
#include "led_indicator.h"
#include "led_indicator_gpio.h"
#include "led_indicator_blink_default.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static led_indicator_handle_t s_handle;

esp_err_t led_init(void)
{
    led_indicator_gpio_config_t gpio_cfg = {
        .is_active_level_high = true,
        .gpio_num = (int32_t)bsp_led_gpio(BSP_LED_STATUS),
    };

    led_indicator_config_t cfg = {
        .blink_lists   = default_led_indicator_blink_lists,
        .blink_list_num = DEFAULT_BLINK_LIST_NUM,
    };

    return led_indicator_new_gpio_device(&cfg, &gpio_cfg, &s_handle);
}

esp_err_t led_on(void)  { return led_indicator_set_on_off(s_handle, true); }
esp_err_t led_off(void) { return led_indicator_set_on_off(s_handle, false); }

esp_err_t led_blink_start(int type) { return led_indicator_start(s_handle, type); }
esp_err_t led_blink_stop(int type)  { return led_indicator_stop(s_handle, type); }

static void led_task(void *arg)
{
    while (1) {
        led_on();
        vTaskDelay(pdMS_TO_TICKS(500));
        led_off();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

esp_err_t led_start(void)
{
    return (xTaskCreate(led_task, "led", 2048, NULL, 3, NULL) == pdPASS)
           ? ESP_OK : ESP_FAIL;
}
