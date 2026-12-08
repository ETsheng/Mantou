#pragma once
#include    <stdint.h>
#include    "esp_err.h"
esp_err_t   display_154lcd_init(void);
esp_err_t   display_154lcd_fill(uint16_t color);
esp_err_t   display_154lcd_backlight(uint8_t percent);
esp_err_t   display_154lcd_draw_image(const uint8_t *data, int w, int h);
esp_err_t   display_154lcd_draw_rect(int x, int y, int w, int h, const uint16_t *data);

