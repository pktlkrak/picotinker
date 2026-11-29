#include "pots_demo.h"

#include "../lib/Adafruit-GFX/Adafruit_GFX.h"
#include "hil.h"
#include <stdint.h>
#include <stdio.h>

#define COLOR_BG ((color_t){0, 0, 0})
#define COLOR_TEXT ((color_t){255, 255, 255})
#define COLOR_FRAME ((color_t){120, 120, 120})
#define COLOR_ROTARY ((color_t){60, 170, 240})
#define COLOR_SLIDER ((color_t){240, 170, 40})
#define COLOR_MARKER ((color_t){240, 80, 80})

#define BAR_X 20
#define BAR_W 200
#define BAR_H 14

static void fill_rect(int16_t x, int16_t y, int16_t w, int16_t h,
                      color_t color) {
    for (int16_t i = 0; i < w; i++) {
        adafruit_gfx_drawFastVLine(x + i, y, h, color);
    }
}

// Latest values, updated once per frame in pots_demo_step().
static potentiometer_state_t pot1;
static potentiometer_state_t pot2;
static potentiometer_state_t pot3;

void pots_demo_init(void) {
    adafruit_gfx_setTextWrap(false);
    adafruit_gfx_setTextSize(1, 1);
}

void pots_demo_step(void) {
    // Read every input exactly once per frame and reuse the values.
    pot1 = hil_get_pot1_state();
    pot2 = hil_get_pot2_state();
    pot3 = hil_get_pot3_state();
}

static void draw_bar(int16_t y, const char *name, potentiometer_state_t value,
                     color_t color) {
    char text[24];
    snprintf(text, sizeof(text), "%s: %3d", name, value);
    adafruit_gfx_setTextColor(COLOR_TEXT);
    adafruit_gfx_setCursor(BAR_X, y - 11);
    adafruit_gfx_print(text);

    adafruit_gfx_drawRect(BAR_X, y, BAR_W, BAR_H, COLOR_FRAME);
    int16_t fill = (int16_t)(((int32_t)(BAR_W - 2) * value) / HIL_POT_MAX);
    fill_rect(BAR_X + 1, y + 1, fill, BAR_H - 2, color);
}

void pots_demo_draw(void) {
    adafruit_gfx_fillScreen(COLOR_BG);

    draw_bar(30, "POT1  ", pot1, COLOR_ROTARY);
    draw_bar(70, "POT2  ", pot2, COLOR_ROTARY);
    draw_bar(110, "SLIDER", pot3, COLOR_SLIDER);

    // A marker moved in 2D by both knobs, sized by the slider.
    const int16_t area_x = BAR_X;
    const int16_t area_y = 140;
    const int16_t area_w = BAR_W;
    const int16_t area_h = 90;
    adafruit_gfx_drawRect(area_x, area_y, area_w, area_h, COLOR_FRAME);

    int16_t cx = area_x + 10 + (int16_t)(((int32_t)(area_w - 20) * pot1) / HIL_POT_MAX);
    int16_t cy = area_y + 10 + (int16_t)(((int32_t)(area_h - 20) * pot2) / HIL_POT_MAX);
    int16_t r = 2 + (int16_t)((8 * (int32_t)pot3) / HIL_POT_MAX);
    adafruit_gfx_fillCircle(cx, cy, r, COLOR_MARKER);
}
