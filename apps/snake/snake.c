#include "snake.h"

#include "graphics/graphics.h"
#include "hil.h"
#include "snake_bitmap.h"
#include "tile.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

void snake_init(snake_game_t *snake) {
    snake->last_update_time = hil_get_time_ms();
    snake->head_pos_x = 10;
    snake->head_pos_y = 10;
    memset(snake->segments, SEGMENT_EMPTY, sizeof(snake->segments));
    snake->segments[0] = DIRECTION_LEFT;
    snake->segments[1] = DIRECTION_LEFT;
    snake->segments[2] = DIRECTION_LEFT;
    snake->segments[3] = DIRECTION_DOWN;
    snake->segments[4] = DIRECTION_DOWN;
    snake->segments[5] = DIRECTION_DOWN;
    snake->segments[6] = DIRECTION_RIGHT;
    snake->segments[7] = DIRECTION_RIGHT;
    snake->segments[8] = DIRECTION_UP;
    snake->snake_last_direction = DIRECTION_RIGHT;
    snake->snake_direction_index = 0;
    snake->last_button_state = hil_get_button_state();
}

static void move_position_by_direction(int8_t *pos_x, int8_t *pos_y,
                                       direction_t direction) {
    switch (direction) {
    case DIRECTION_UP:
        *pos_y -= 1;
        if (*pos_y < 0)
            *pos_y = TILE_COUNT_Y - 1;
        break;
    case DIRECTION_DOWN:
        *pos_y += 1;
        if (*pos_y >= TILE_COUNT_Y)
            *pos_y = 0;
        break;
    case DIRECTION_LEFT:
        *pos_x -= 1;
        if (*pos_x < 0)
            *pos_x = TILE_COUNT_X - 1;
        break;
    default:
        *pos_x += 1;
        if (*pos_x >= TILE_COUNT_X)
            *pos_x = 0;
        break;
    }
}

static void draw_segment(direction_t direction, direction_t next_direction,
                         uint8_t screen_pos_x, uint8_t screen_pos_y) {
    switch (direction) {
    case DIRECTION_UP:
        switch (next_direction) {
        case DIRECTION_UP:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y,
                                 snake_rotated_bitmap, 12, 12);
            break;
        case DIRECTION_LEFT:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, true,
                                         false);
            break;
        case DIRECTION_RIGHT:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, false,
                                         false);
            break;
        default:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_tail_rotated_bitmap, 12, 12,
                                         false, true);
        }
        break;
    case DIRECTION_DOWN:
        switch (next_direction) {
        case DIRECTION_DOWN:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y,
                                 snake_rotated_bitmap, 12, 12);
            break;
        case DIRECTION_LEFT:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, true,
                                         true);
            break;
        case DIRECTION_RIGHT:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, false,
                                         true);
            break;
        default:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y,
                                 snake_tail_rotated_bitmap, 12, 12);
        }
        break;
    case DIRECTION_LEFT:
        switch (next_direction) {
        case DIRECTION_LEFT:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y, snake_bitmap, 12,
                                 12);
            break;
        case DIRECTION_UP:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, false,
                                         true);
            break;
        case DIRECTION_DOWN:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, false,
                                         false);
            break;
        default:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_tail_bitmap, 12, 12, true,
                                         false);
            break;
        }
        break;
    case DIRECTION_RIGHT:
        switch (next_direction) {
        case DIRECTION_RIGHT:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y, snake_bitmap, 12,
                                 12);
            break;
        case DIRECTION_UP:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, true,
                                         true);
            break;
        case DIRECTION_DOWN:
            graphics_draw_bitmap_flipped(screen_pos_x, screen_pos_y,
                                         snake_corner_bitmap, 12, 12, true,
                                         false);
            break;
        default:
            graphics_draw_bitmap(screen_pos_x, screen_pos_y, snake_tail_bitmap,
                                 12, 12);
        }
        break;
    }
}

void snake_render(snake_game_t *snake) {
    // graphics_draw_bitmap_flipped(100, 100, snake_bitmap, 6, 6, false, false);
    // graphics_draw_bitmap_flipped(120, 100, snake_bitmap, 6, 6, false, true);
    // graphics_draw_bitmap_flipped(140, 100, snake_bitmap, 6, 6, true, true);
    // graphics_draw_bitmap_flipped(160, 100, snake_corner_bitmap, 12, 12, true,
    // false);
    // graphics_draw_bitmap(150, 150, apple_bitmap, 12, 12);

    int8_t pos_x = snake->head_pos_x, pos_y = snake->head_pos_y;

    switch (snake->segments[0]) {
    case DIRECTION_UP:
        graphics_draw_bitmap(pos_x * TILE_SIZE, pos_y * TILE_SIZE,
                             snake_head_rotated_bitmap, 12, 12);
        break;
    case DIRECTION_DOWN:
        graphics_draw_bitmap_flipped(pos_x * TILE_SIZE, pos_y * TILE_SIZE,
                                     snake_head_rotated_bitmap, 12, 12, false,
                                     true);
        break;
    case DIRECTION_LEFT:
        graphics_draw_bitmap(pos_x * TILE_SIZE, pos_y * TILE_SIZE,
                             snake_head_bitmap, 12, 12);
        break;
    default:
        graphics_draw_bitmap_flipped(pos_x * TILE_SIZE, pos_y * TILE_SIZE,
                                     snake_head_bitmap, 12, 12, true, false);
        break;
    }

    size_t segment_index = 0;
    while (segment_index < sizeof(snake->segments) / sizeof(direction_t) - 1 &&
           snake->segments[segment_index] != SEGMENT_EMPTY) {
        direction_t direction = snake->segments[segment_index];
        move_position_by_direction(&pos_x, &pos_y, direction);
        direction_t next_direction = snake->segments[segment_index + 1];

        uint8_t screen_pos_x = pos_x * TILE_SIZE;
        uint8_t screen_pos_y = pos_y * TILE_SIZE;

        draw_segment(direction, next_direction, screen_pos_x, screen_pos_y);

        segment_index++;
    }
}

static size_t get_snake_length(snake_game_t *snake) {
    size_t segment_index = 0;
    while (segment_index < sizeof(snake->segments) / sizeof(direction_t) - 1 &&
           snake->segments[segment_index] != SEGMENT_EMPTY) {
        segment_index++;
    }
    return segment_index;
}

void snake_update(snake_game_t *snake) {
    uint64_t time = hil_get_time_ms();

    hil_button_state_t button_state = hil_get_button_state();
    hil_button_state_t last_button_state = snake->last_button_state;
    bool up =
        (button_state & HIL_BUTTON_UP) && !(last_button_state & HIL_BUTTON_UP);
    bool down = (button_state & HIL_BUTTON_DOWN) &&
                !(last_button_state & HIL_BUTTON_DOWN);
    bool left = (button_state & HIL_BUTTON_LEFT) &&
                !(last_button_state & HIL_BUTTON_LEFT);
    bool right = (button_state & HIL_BUTTON_RIGHT) &&
                 !(last_button_state & HIL_BUTTON_RIGHT);
    snake->last_button_state = button_state;

    if (snake->snake_direction_index < 2) {
        direction_t last_direction = (snake->snake_direction_index == 0)
                                         ? snake->snake_last_direction
                                         : snake->snake_directions[0];
        if (up && last_direction != DIRECTION_UP &&
            last_direction != DIRECTION_DOWN) {
            snake->snake_directions[snake->snake_direction_index++] =
                DIRECTION_UP;
        } else if (down && last_direction != DIRECTION_DOWN &&
                   last_direction != DIRECTION_UP) {
            snake->snake_directions[snake->snake_direction_index++] =
                DIRECTION_DOWN;
        } else if (left && last_direction != DIRECTION_LEFT &&
                   last_direction != DIRECTION_RIGHT) {
            snake->snake_directions[snake->snake_direction_index++] =
                DIRECTION_LEFT;
        } else if (right && last_direction != DIRECTION_RIGHT &&
                   last_direction != DIRECTION_LEFT) {
            snake->snake_directions[snake->snake_direction_index++] =
                DIRECTION_RIGHT;
        }
    }

    if (time - snake->last_update_time >= 300) {
        snake->last_update_time = time;

        if (snake->snake_direction_index > 0) {
            snake->snake_last_direction = snake->snake_directions[0];
            snake->snake_directions[0] = snake->snake_directions[1];
            snake->snake_direction_index--;
        }

        size_t snake_length = get_snake_length(snake);
        for (size_t segment_index = snake_length - 1; segment_index > 0;
             segment_index--) {
            snake->segments[segment_index] = snake->segments[segment_index - 1];
        }

        int8_t pos_x = snake->head_pos_x;
        int8_t pos_y = snake->head_pos_y;
        move_position_by_direction(&pos_x, &pos_y, snake->snake_last_direction);
        snake->head_pos_x = (uint8_t)pos_x;
        snake->head_pos_y = (uint8_t)pos_y;

        direction_t *first_segment = &snake->segments[0];
        switch (snake->snake_last_direction) {
        case DIRECTION_UP:
            *first_segment = DIRECTION_DOWN;
            break;
        case DIRECTION_DOWN:
            *first_segment = DIRECTION_UP;
            break;
        case DIRECTION_LEFT:
            *first_segment = DIRECTION_RIGHT;
            break;
        case DIRECTION_RIGHT:
            *first_segment = DIRECTION_LEFT;
            break;
        }
    }
}
