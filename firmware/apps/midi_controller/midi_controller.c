#include "midi_controller.h"
#include "tusb.h"

void midi_controller_init(void) {
    tusb_init();
}

void midi_controller_step(hil_button_state_t *btn_state) {
    (void)btn_state;
    tud_task();
}