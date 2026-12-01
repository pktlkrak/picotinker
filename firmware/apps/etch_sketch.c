#include "hil.h"
#include <stdint.h>
#include <stdlib.h>

static potentiometer_state_t x;
static potentiometer_state_t y;
static potentiometer_state_t bar_x;
static potentiometer_state_t prev_px;
static potentiometer_state_t prev_py;
static potentiometer_state_t prev_bx;

void etch_init(void) {
    x = hil_get_pot1_state();
    y = hil_get_pot2_state();
    bar_x = hil_get_pot3_state();
    prev_px = x;
    prev_py = y;
    prev_bx = bar_x;
}

static inline uint8_t convert_to_px(potentiometer_state_t in) {
    uint16_t t = (uint16_t)in * (SCREEN_SIZE_X - 1) + 128;
    return (uint8_t)((t + (t >> 8)) >> 8);
}

static void draw_line(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
    int16_t dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t dy = (y1 > y0) ? -(int16_t)(y1 - y0) : -(int16_t)(y0 - y1);
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx + dy;
    uint8_t *buffer = hil_get_display_buffer();

    while (1) {
        size_t index = ((size_t)y0 * SCREEN_SIZE_X + x0) * 3;
        buffer[index + 0] = 0xff;
        buffer[index + 1] = 0xff;
        buffer[index + 2] = 0xff;
        if (x0 == x1 && y0 == y1)
            break;
        int16_t e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

static void clear_line(uint8_t x0, uint8_t x1) {
    if (x0 == x1)
        return;

    uint8_t *buffer = hil_get_display_buffer();
    uint8_t start = (x0 < x1) ? x0 : x1;
    uint8_t end = (x0 > x1) ? x0 : x1;
    for (uint8_t i = start; i <= end; i++) {
        for (uint8_t y = 0; y < SCREEN_SIZE_Y; y++) {
            buffer[(y * SCREEN_SIZE_X + i) * 3 + 0] = 0x00;
            buffer[(y * SCREEN_SIZE_X + i) * 3 + 1] = 0x00;
            buffer[(y * SCREEN_SIZE_X + i) * 3 + 2] = 0x00;
        }
    }
}

void etch_step(void) {
    x = hil_get_pot1_state();
    y = hil_get_pot2_state();
    bar_x = hil_get_pot3_state();

    draw_line(convert_to_px(prev_px), convert_to_px(prev_py), convert_to_px(x),
              convert_to_px(y));

    clear_line(convert_to_px(prev_bx), convert_to_px(bar_x));

    prev_px = x;
    prev_py = y;
    prev_bx = bar_x;
}
