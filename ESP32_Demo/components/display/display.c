#include    "display.h"
#include    "bsp.h"
#include    "driver/spi_master.h"
#include    "driver/ledc.h"
#include    "esp_lcd_panel_io.h"
#include    "esp_lcd_panel_vendor.h"
#include    "esp_lcd_panel_ops.h"
#include    "esp_log.h"

static const char *TAG = "Display_1.54LCD";
static esp_lcd_panel_handle_t s_panel;

#define     H_RES   240
#define     V_RES   240

esp_err_t display_154lcd_init(void)
{
    spi_bus_config_t bus = {
        .mosi_io_num = PIN_LCD_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_LCD_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = H_RES * 2 * 10,
    };

    esp_err_t err = spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO);
    if(err != ESP_OK)
    {
        ESP_LOGE(TAG,"spi bus: %s", esp_err_to_name(err));
        return err;
    }

    esp_lcd_panel_io_spi_config_t io_cfg = {
        .cs_gpio_num = PIN_LCD_CS,
        .dc_gpio_num = PIN_LCD_DC,
        .spi_mode = 0,
        .pclk_hz = 10*1000*1000,
        .trans_queue_depth = 1,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };

    esp_lcd_panel_io_handle_t io;
    err = esp_lcd_new_panel_io_spi(SPI2_HOST,&io_cfg,&io);
    if(err != ESP_OK)
    {
        ESP_LOGE(TAG,"panel io: %s",esp_err_to_name(err));
        return err;
    }

    esp_lcd_panel_dev_config_t dev = {
        .reset_gpio_num = PIN_LCD_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
        .bits_per_pixel = 16,
    };
    err = esp_lcd_new_panel_st7789(io, &dev, &s_panel);
    if(err != ESP_OK)
    {
        ESP_LOGE(TAG,"panel: %s",esp_err_to_name(err));
        return err;
    }

    esp_lcd_panel_reset(s_panel);
    esp_lcd_panel_init(s_panel);
    esp_lcd_panel_set_gap(s_panel,0,0);
    esp_lcd_panel_invert_color(s_panel,true);
    esp_lcd_panel_disp_on_off(s_panel,true);

    ledc_timer_config_t tcfg = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&tcfg);

    ledc_channel_config_t ccfg = {
        .gpio_num = PIN_LCD_BLK,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };
    ledc_channel_config(&ccfg);

    ESP_LOGI(TAG,"st7789 ready, %dx%d",H_RES,V_RES);

    return ESP_OK;
}

esp_err_t display_154lcd_fill(uint16_t color)
{
    static uint16_t line[H_RES];

    for(int i = 0; i < H_RES; i++)
    {
        line[i] = color;
    }
    for (int y = 0; y < V_RES; y++)
    {
        esp_lcd_panel_draw_bitmap(s_panel,0,y,H_RES,y+1,line);
    }
    return ESP_OK;
}

esp_err_t display_154lcd_backlight(uint8_t percent)
{
    if(percent > 100)
    {
        percent = 100;
    }

    ledc_set_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0, percent * 1023/100);
    ledc_update_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0);

    return ESP_OK;
}

esp_err_t display_154lcd_draw_image(const uint8_t *data, int w, int h)
{
    static uint16_t buf[240 * 20];
    const uint8_t *p = data;

    for (int y = 0; y < h; y += 20) {
        int rows = (y + 20 <= h) ? 20 : (h - y);
        memcpy(buf, p, rows * w * 2);
        esp_lcd_panel_draw_bitmap(s_panel, 0, y, w, y + rows, buf);
        p += rows * w * 2;
    }
    return ESP_OK;
}

esp_err_t display_154lcd_draw_rect(int x, int y, int w, int h, const uint16_t *data)
{
    return esp_lcd_panel_draw_bitmap(s_panel,x,y,x+w,y+h,data);
}
