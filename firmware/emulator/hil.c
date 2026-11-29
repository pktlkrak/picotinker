#include "hil.h"

#include "render_texture.h"
#include "sim_pots.h"
#include "window.h"
#include <SDL3/SDL_timer.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

void hil_init() { window_init(); }

uint8_t *hil_get_display_buffer() { return render_texture_get_buffer(); }

void hil_debug_init() {}
void hil_debug_printf(const char *format, ...) {
    va_list vl;
    va_start(vl, format);
    printf("[HIL DEBUG]: ");
    vprintf(format, vl);
    va_end(vl);
}

void hil_display() {
    window_poll_events();
    window_render();
}

hil_button_state_t hil_get_button_state() {
    return window_get_current_button_state();
}

potentiometer_state_t hil_get_pot1_state() {
    return sim_pots_get(SIM_POT_1);
}
potentiometer_state_t hil_get_pot2_state() {
    return sim_pots_get(SIM_POT_2);
}
potentiometer_state_t hil_get_pot3_state() {
    return sim_pots_get(SIM_POT_3);
}

void hil_wait() {}

void hil_sleep(int millis) {}

uint64_t hil_get_time() { return SDL_GetTicks(); }
