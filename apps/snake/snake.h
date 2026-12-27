#pragma once
#include "tile.h"
#include <stddef.h>
#include <stdint.h>

#define SEGMENT_EMPTY 0
#define DIRECTION_UP 1
#define DIRECTION_DOWN 2
#define DIRECTION_LEFT 3
#define DIRECTION_RIGHT 4

typedef uint8_t direction_t;

typedef struct {
    uint64_t last_update_time;
    uint8_t head_pos_x;
    uint8_t head_pos_y;
    uint8_t apple_pos_x;
    uint8_t apple_pos_y;
    direction_t segments[TILE_COUNT_X * TILE_COUNT_Y + 1];
    direction_t snake_last_direction;
    direction_t snake_directions[2];
    size_t snake_direction_index;
    hil_button_state_t last_button_state;
    bool game_over;
    int score;
    uint8_t colision_map[TILE_COUNT_X * TILE_COUNT_Y];
} snake_game_t;

void snake_init(snake_game_t *snake);
void snake_render(snake_game_t *snake);
void snake_update(snake_game_t *snake);
