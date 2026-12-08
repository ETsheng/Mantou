#pragma once
#include <stdbool.h>
#include "esp_err.h"

esp_err_t led_init(void);
esp_err_t led_on(void);
esp_err_t led_off(void);
esp_err_t led_blink_start(int type);
esp_err_t led_blink_stop(int type);

esp_err_t led_start(void);