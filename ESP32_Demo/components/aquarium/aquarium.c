#include    "aquarium.h"
#include    "display.h"
#include    "esp_log.h"
#include    "esp_random.h"
#include    "freertos/FreeRTOS.h"
#include    "freertos/task.h"
#include    <string.h>


static const char *TAG = "aqua";

#define     SCR_W       240
#define     SCR_H       240
#define     FISH_W      24
#define     FISH_H      24
#define     FISH_NUM    3
#define     FISH_TOP    12
#define     FISH_BOT    130

extern const uint8_t cyber_bg_start[]      asm("_binary_cyber_bg_bin_start");
extern const uint8_t fish_a_r_start[]       asm("_binary_cyber_fish_A_R_bin_start");
extern const uint8_t fish_a_l_start[]       asm("_binary_cyber_fish_A_L_bin_start");
extern const uint8_t fish_b_r_start[]       asm("_binary_cyber_fish_B_R_bin_start");
extern const uint8_t fish_b_l_start[]       asm("_binary_cyber_fish_B_L_bin_start");
extern const uint8_t fish_c_r_start[]       asm("_binary_cyber_fish_C_R_bin_start");
extern const uint8_t fish_c_l_start[]       asm("_binary_cyber_fish_C_L_bin_start");

typedef struct {
    int16_t x, y;
    int8_t  vx, vy;
    uint8_t face;                 /* 0=右 1=左 */
    const uint8_t *spr_r;
    const uint8_t *spr_l;
    TickType_t next_turn;
    uint16_t buf_erase[FISH_W * FISH_H];
    uint16_t buf_draw[FISH_W * FISH_H];
} fish_t;


static fish_t s_fish[FISH_NUM] = {
    { .x =  36, .y =  56, .vx =  1, .vy =  0, .face = 0,
      .spr_r = fish_a_r_start, .spr_l = fish_a_l_start },
    { .x = 150, .y =  84, .vx = -1, .vy =  1, .face = 1,
      .spr_r = fish_b_r_start, .spr_l = fish_b_l_start },
    { .x =  74, .y = 118, .vx =  1, .vy = -1, .face = 0,
      .spr_r = fish_c_r_start, .spr_l = fish_c_l_start },
};

/* 从 Flash 背景里读一个像素 */
static inline uint16_t bg_px(int x, int y)
{
    const uint8_t *p = cyber_bg_start + ((size_t)y * SCR_W + x) * 2;
    return (uint16_t)(p[0] | (p[1] << 8));
}

/* 把背景的一块拷到 RAM */
static void bg_read(int x, int y, int w, int h, uint16_t *dst)
{
    for (int j = 0; j < h; j++) {
        memcpy(dst + (size_t)j * w,
               cyber_bg_start + ((size_t)(y + j) * SCR_W + x) * 2,
               (size_t)w * 2);
    }
}

static void erase_fish(fish_t *f)
{
    bg_read(f->x, f->y, FISH_W, FISH_H, f->buf_erase);
    display_154lcd_draw_rect(f->x, f->y, FISH_W, FISH_H, f->buf_erase);
}

static void draw_fish(fish_t *f)
{
    const uint8_t *spr = f->face ? f->spr_l : f->spr_r;

    for (int j = 0; j < FISH_H; j++) {
        for (int i = 0; i < FISH_W; i++) {
            const uint8_t *p = spr + ((size_t)j * FISH_W + i) * 2;
            uint16_t c = (uint16_t)(p[0] | (p[1] << 8));
            f->buf_draw[(size_t)j * FISH_W + i] =
                (c == 0) ? bg_px(f->x + i, f->y + j) : c;
        }
    }
    display_154lcd_draw_rect(f->x, f->y, FISH_W, FISH_H, f->buf_draw);
}

static void move_fish(fish_t *f)
{
    if (xTaskGetTickCount() >= f->next_turn) {
        f->vy = (int8_t)(esp_random() % 3) - 1;
        f->next_turn = xTaskGetTickCount() + pdMS_TO_TICKS(900 + esp_random() % 1600);
    }

    f->x += f->vx;
    f->y += f->vy;

    if (f->x <= 0) {
        f->x = 0;
        f->vx = -f->vx;
    } else if (f->x >= SCR_W - FISH_W) {
        f->x = SCR_W - FISH_W;
        f->vx = -f->vx;
    }

    if (f->y <= FISH_TOP) {
        f->y = FISH_TOP;
        f->vy = -f->vy;
    } else if (f->y >= FISH_BOT) {
        f->y = FISH_BOT;
        f->vy = -f->vy;
    }

    f->face = (f->vx < 0) ? 1 : 0;    /* 朝向永远跟着速度走 */
}

static void aquarium_task(void *arg)
{
    TickType_t t = xTaskGetTickCount();
    for (int i = 0; i < FISH_NUM; i++) {
        s_fish[i].next_turn = t + pdMS_TO_TICKS(800 + esp_random() % 1500);
    }

    while (1) {
        for (int i = 0; i < FISH_NUM; i++) {
            fish_t *f = &s_fish[i];
            erase_fish(f);
            move_fish(f);
            draw_fish(f);
        }
        vTaskDelay(pdMS_TO_TICKS(40));      /* 25 fps */
    }
}

esp_err_t aquarium_start(void)
{
    /* 一次性铺背景，20 行一块 */
    static uint16_t line[SCR_W * 20];
    for (int y = 0; y < SCR_H; y += 20) {
        bg_read(0, y, SCR_W, 20, line);
        display_154lcd_draw_rect(0, y, SCR_W, 20, line);
    }

    /* 先把鱼画上去 */
    for (int i = 0; i < FISH_NUM; i++) {
        draw_fish(&s_fish[i]);
    }

    BaseType_t ok = xTaskCreate(aquarium_task, "aqua", 4096, NULL, 4, NULL);
    if (ok != pdPASS) {
        ESP_LOGE(TAG, "task create failed");
        return ESP_FAIL;
    }

    ESP_LOGI(TAG, "aquarium running");
    return ESP_OK;
}

