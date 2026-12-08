#include "bsp.h"

#define LED_STATUS_GPIO   GPIO_NUM_2

esp_err_t bsp_init(void)
{
    // 目前没有需要上电初始化的板级外设
    return ESP_OK;
}

gpio_num_t bsp_led_gpio(bsp_led_t led)
{
    switch (led) {
    case BSP_LED_STATUS: return LED_STATUS_GPIO;
    default:             return GPIO_NUM_NC;
    }
}