#include "hil.h"
#include "publish.h"

#include "render_texture.h"
#include "window.h"
#include <SDL3/SDL_timer.h>
#include <sched.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef _WIN32
#include <Windows.h>
#endif

static bool has_inited = false;
PUBLIC void hil_init() {
    if (!has_inited) {
        has_inited = true;
        window_init();
    }
}

PUBLIC uint8_t *hil_get_display_buffer() { return render_texture_get_buffer(); }

PUBLIC void hil_display_set_rotation(disp_rotation_t rot) {
    /*
    Probably shouldn't even be handled, since we want the user
    to see the emulator correctly
    */
}

PUBLIC void hil_debug_init() {}
PUBLIC void hil_debug_printf(const char *format, ...) {
    va_list vl;
    va_start(vl, format);
    printf("[HIL DEBUG]: ");
    vprintf(format, vl);
    va_end(vl);
}

PUBLIC void hil_display() {
    window_poll_events();
    window_render();
}

PUBLIC hil_button_state_t hil_get_button_state() {
    return window_get_current_button_state();
}

bool hil_measure_air_pressure_temperature(int32_t *pressure,
                                          float *temperature) {
    *pressure = -1;
    *temperature = -1.0f;
    return false;
}

PUBLIC void hil_wait() {}

PUBLIC void hil_sleep(int millis) {}

PUBLIC uint64_t hil_get_time_ms() { return SDL_GetTicks(); }
PUBLIC uint64_t hil_get_time_us() { return SDL_GetTicks() * 1000; }

PUBLIC void hil_tight_loop() {
#ifdef __linux__
    sched_yield();
#elifdef _WIN32
    Sleep(0);
#endif
}
