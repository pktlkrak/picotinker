#include "apps/tetris.h"
#include "apps/media_controller/media_controller.h"
#include "hil.h"
#include <string.h>

void super_advanced_fps_meter_draw() {
    static volatile int start = 0;

    uint8_t *buffer = hil_get_display_buffer();

    buffer[start * 3 + 0] = 0xFF;
    buffer[start * 3 + 1] = 0xFF;
    buffer[start * 3 + 2] = 0xFF;

    start += 1;
    if (start == 240 * 240) {
        start = 0;
        memset(buffer, 0, SCREEN_SIZE_X * SCREEN_SIZE_Y * 3);
    }
}

int main() {
    hil_button_state_t btns;
    hil_init();
    hil_debug_init();
    hil_debug_printf(
        "Hello, the answer to life, universe and everything is %d\n", 42);

    //tetris_init();
    media_controller_init();
    while (1) {
        btns = hil_get_button_state();
        //tetris_step(&btns);
        //tetris_draw();
        media_controller_step(&btns);
        //hil_display();
    }
}
