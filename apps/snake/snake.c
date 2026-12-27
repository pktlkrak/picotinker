#include "snake.h"

#include "apple_bitmap.h"
#include "graphics/color.h"
#include "graphics/graphics.h"
#include "hil.h"
#include "lib/Adafruit-GFX/Adafruit_GFX.h"
#include "snake_bitmap.h"
#include "tile.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAME_OVER_WAIT_TIME 1000
#define FRAME_TIME 200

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

static void update_colision_map(uint8_t *colision_map, uint8_t x, uint8_t y,
                                bool state) {
    size_t pos = y * TILE_COUNT_Y + x;
    uint8_t *cell = colision_map + (pos >> 3);
    size_t bit = pos & 0b111;
    if (state) {
        *cell |= (1 << bit);
    } else {
        *cell &= ~(1 << bit);
    }
}

static bool colision_map_get(uint8_t *colision_map, uint8_t x, uint8_t y) {
    size_t pos = y * TILE_COUNT_Y + x;
    uint8_t *cell = colision_map + (pos >> 3);
    size_t bit = pos & 0b111;
    return (*cell & (1 << bit)) ? true : false;
}

static void add_snake_to_colision_map(snake_game_t *game, bool state,
                                      bool skip_last_segment) {
    int8_t pos_x = game->head_pos_x, pos_y = game->head_pos_y;
    update_colision_map(game->colision_map, (uint8_t)pos_x, (uint8_t)pos_y,
                        state);
    size_t segment_index = 0;
    while (game->segments[segment_index + (int)skip_last_segment] !=
           SEGMENT_EMPTY) {
        direction_t direction = game->segments[segment_index];
        move_position_by_direction(&pos_x, &pos_y, direction);

        update_colision_map(game->colision_map, (uint8_t)pos_x, (uint8_t)pos_y,
                            state);

        segment_index++;
    }
}

static void generate_apple(snake_game_t *game) {
    add_snake_to_colision_map(game, true, false);

    uint8_t apple_pos_x, apple_pos_y;
    bool snake_collision = false;
    // I know this is a really dumb way to do this, but implementing some prefix
    // sum binary search seems like an overkill. In the worst case it will
    // spin... FOREVER
    do {
        snake_collision = false;

        apple_pos_x = rand() % TILE_COUNT_X;
        apple_pos_y = rand() % TILE_COUNT_Y;

        snake_collision =
            colision_map_get(game->colision_map, apple_pos_x, apple_pos_y);
    } while (snake_collision);
    game->apple_pos_x = apple_pos_x;
    game->apple_pos_y = apple_pos_y;

    // Clear the map (faster than memsetting the whole array to 0)
    add_snake_to_colision_map(game, false, false);
}

void snake_init(snake_game_t *game) {
    game->last_update_time = hil_get_time_ms();
    size_t segment_index = 0;
    game->segments[0] = DIRECTION_LEFT;
    game->segments[1] = DIRECTION_LEFT;
    game->segments[2] = SEGMENT_EMPTY;
    game->snake_last_direction = DIRECTION_RIGHT;
    game->snake_direction_index = 0;
    game->head_pos_x = TILE_COUNT_X / 2;
    game->head_pos_y = TILE_COUNT_Y / 2;
    generate_apple(game);
    game->last_button_state = hil_get_button_state();
    game->game_over = false;
    game->score = 0;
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
            graphics_draw_bitmap(screen_pos_x, screen_pos_y,
                                 snake_corner_bitmap, 12, 12);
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
            graphics_draw_bitmap(screen_pos_x, screen_pos_y,
                                 snake_corner_bitmap, 12, 12);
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

static void draw_score(int score) {
    char score_text[10];
    snprintf(score_text, sizeof(score_text) / sizeof(char), "%d", score);
    adafruit_gfx_setTextSize(1, 1);
    adafruit_gfx_setTextColor((color_t){255, 255, 255});
    adafruit_gfx_setCursor(8, 8);
    adafruit_gfx_print(score_text);
}

static void draw_game_over_text() {
    adafruit_gfx_setTextSize(2, 2);
    adafruit_gfx_setTextColor((color_t){230, 30, 30});
    int16_t x, y;
    uint16_t w, h;
    adafruit_gfx_getTextBounds("GAME OVER", 0, 0, &x, &y, &w, &h);
    adafruit_gfx_setCursor(SCREEN_SIZE_X / 2 - w / 2,
                           SCREEN_SIZE_Y / 2 - h / 2);
    adafruit_gfx_print("GAME OVER");
}

static void draw_head(int8_t pos_x, int8_t pos_y, direction_t first_segment) {
    switch (first_segment) {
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
}

void snake_render(snake_game_t *game) {
    graphics_draw_bitmap(game->apple_pos_x * TILE_SIZE,
                         game->apple_pos_y * TILE_SIZE, apple_bitmap, 12, 12);

    int8_t pos_x = game->head_pos_x, pos_y = game->head_pos_y;
    draw_head(pos_x, pos_y, game->segments[0]);

    size_t segment_index = 0;
    while (game->segments[segment_index] != SEGMENT_EMPTY) {
        direction_t direction = game->segments[segment_index];
        move_position_by_direction(&pos_x, &pos_y, direction);
        direction_t next_direction = game->segments[segment_index + 1];

        uint8_t screen_pos_x = pos_x * TILE_SIZE;
        uint8_t screen_pos_y = pos_y * TILE_SIZE;

        draw_segment(direction, next_direction, screen_pos_x, screen_pos_y);

        segment_index++;
    }

    draw_score(game->score);

    if (game->game_over) {
        draw_game_over_text();
    }
}

static size_t get_snake_length(snake_game_t *game) {
    size_t segment_index = 0;
    while (game->segments[segment_index] != SEGMENT_EMPTY) {
        segment_index++;
    }
    return segment_index;
}

static void move_snake_body(size_t snake_length, direction_t *segments) {
    for (size_t segment_index = snake_length - 1; segment_index > 0;
         segment_index--) {
        segments[segment_index] = segments[segment_index - 1];
    }
}

static void move_snake(snake_game_t *game) {
    if (game->snake_direction_index > 0) {
        game->snake_last_direction = game->snake_directions[0];
        game->snake_directions[0] = game->snake_directions[1];
        game->snake_direction_index--;
    }

    add_snake_to_colision_map(game, true, true);
    size_t snake_length = get_snake_length(game);
    direction_t last_segment = game->segments[snake_length - 1];

    int8_t head_pos_x = game->head_pos_x;
    int8_t head_pos_y = game->head_pos_y;
    move_position_by_direction(&head_pos_x, &head_pos_y,
                               game->snake_last_direction);

    if (colision_map_get(game->colision_map, head_pos_x, head_pos_y)) {
        game->game_over = true;
        add_snake_to_colision_map(game, false, true);
        return;
    }

    add_snake_to_colision_map(game, false, true);

    move_snake_body(snake_length, game->segments);

    game->head_pos_x = (uint8_t)head_pos_x;
    game->head_pos_y = (uint8_t)head_pos_y;

    if (snake_length < TILE_COUNT_X * TILE_COUNT_Y - 1 &&
        head_pos_x == game->apple_pos_x && head_pos_y == game->apple_pos_y) {
        game->score++;
        game->segments[snake_length] = last_segment;
        game->segments[snake_length + 1] = SEGMENT_EMPTY;
        generate_apple(game);
    }

    direction_t *first_segment = &game->segments[0];
    switch (game->snake_last_direction) {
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

static void process_buttons(hil_button_state_t *last_button_state, bool *up,
                            bool *down, bool *left, bool *right) {
    hil_button_state_t button_state = hil_get_button_state();
    *up =
        (button_state & HIL_BUTTON_UP) && !(*last_button_state & HIL_BUTTON_UP);
    *down = (button_state & HIL_BUTTON_DOWN) &&
            !(*last_button_state & HIL_BUTTON_DOWN);
    *left = (button_state & HIL_BUTTON_LEFT) &&
            !(*last_button_state & HIL_BUTTON_LEFT);
    *right = (button_state & HIL_BUTTON_RIGHT) &&
             !(*last_button_state & HIL_BUTTON_RIGHT);
    *last_button_state = button_state;
}

void snake_update(snake_game_t *game) {
    bool up, down, left, right;
    process_buttons(&game->last_button_state, &up, &down, &left, &right);

    uint64_t time = hil_get_time_ms();
    if (game->game_over) {
        if (time - game->last_update_time >= GAME_OVER_WAIT_TIME &&
            (up || down || left || right)) {
            snake_init(game);
        } else {
            return;
        }
    }

    if (game->snake_direction_index < 2) {
        direction_t last_direction = (game->snake_direction_index == 0)
                                         ? game->snake_last_direction
                                         : game->snake_directions[0];
        if (up && last_direction != DIRECTION_UP &&
            last_direction != DIRECTION_DOWN) {
            game->snake_directions[game->snake_direction_index++] =
                DIRECTION_UP;
        } else if (down && last_direction != DIRECTION_DOWN &&
                   last_direction != DIRECTION_UP) {
            game->snake_directions[game->snake_direction_index++] =
                DIRECTION_DOWN;
        } else if (left && last_direction != DIRECTION_LEFT &&
                   last_direction != DIRECTION_RIGHT) {
            game->snake_directions[game->snake_direction_index++] =
                DIRECTION_LEFT;
        } else if (right && last_direction != DIRECTION_RIGHT &&
                   last_direction != DIRECTION_LEFT) {
            game->snake_directions[game->snake_direction_index++] =
                DIRECTION_RIGHT;
        }
    }

    if (time - game->last_update_time >= FRAME_TIME) {
        game->last_update_time = time;

        move_snake(game);
    }
}
