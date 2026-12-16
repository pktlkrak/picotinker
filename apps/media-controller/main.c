#include "../../firmware/hil/environment.h"
#include "../../firmware/hil/hil.h"
#include "media_controller.h"

PICOTINKER_APP("Media Controller");

int main() {
    hil_init();
    hil_debug_init();
    media_controller_init();
    while (1) {
        hil_button_state_t btns = hil_get_button_state();
        media_controller_step(&btns);
    }
}
