#include "../../firmware/hil/environment.h"
#include "hil.h"
#include "snake.h"
#include <string.h>

PICOTINKER_APP("Snake");

static snake_game_t game;

int main() {
    hil_init();
    hil_debug_init();
    hil_display_set_rotation(HIL_ROTATION_BUTTONS_DOWN);
    snake_init(&game);
    while (1) {
        memset(hil_get_display_buffer(), 0, SCREEN_SIZE_X * SCREEN_SIZE_Y * 3);
        snake_render(&game);
        hil_display();
        snake_update(&game);
    }
}
