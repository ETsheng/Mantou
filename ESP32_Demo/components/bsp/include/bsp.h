#pragma once
#include "driver/gpio.h"
#include "esp_err.h"

#define     PIN_LCD_SCLK    18
#define     PIN_LCD_MOSI    23
#define     PIN_LCD_CS      5
#define     PIN_LCD_DC      4
#define     PIN_LCD_RST     13
#define     PIN_LCD_BLK     27

typedef enum {
    BSP_LED_STATUS = 0,
    BSP_LED_MAX
} bsp_led_t;

esp_err_t bsp_init(void);
gpio_num_t bsp_led_gpio(bsp_led_t led);