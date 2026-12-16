#include "media_controller.h"
// #include "hid_usb.h"  // USB off for now (system owns USB)
#include <stdbool.h>
#include <stdio.h>

void media_controller_init(void) {
    // hid_usb_init();  // USB off for now (system owns USB)
}

/* USB off for now (system owns USB)
static void handle_input(const hil_button_state_t *btn_state) {
    switch (*btn_state) {
        case HIL_BUTTON_DPAD_UP:
            hid_usb_set_key(MEDIA_KEY_PLAY_PAUSE);
            break;
        case HIL_BUTTON_DPAD_LEFT:
            hid_usb_set_key(MEDIA_KEY_PREVIOUS);
            break;
        case HIL_BUTTON_DPAD_RIGHT:
            hid_usb_set_key(MEDIA_KEY_NEXT);
            break;
        case HIL_BUTTON_DPAD_DOWN:
            hid_usb_set_key(MEDIA_KEY_MUTE);
            break;
        case HIL_BUTTON_UP:
            hid_usb_set_key(MEDIA_KEY_VOLUME_UP);
            break;
        case HIL_BUTTON_DOWN:
            hid_usb_set_key(MEDIA_KEY_VOLUME_DOWN);
            break;
        default:
            hid_usb_set_key(MEDIA_KEY_NONE);
    }
}
*/


void media_controller_step(hil_button_state_t *btn_state) {
    // debug 
    static hil_button_state_t last = 0;
    if (*btn_state != last) {
        hil_debug_printf("buttons: 0x%03X\n", *btn_state);
        last = *btn_state;
    }

    // USB off for now (system owns USB)
    // hid_usb_task();
    //
    // if(hid_usb_ready()) {
    //     handle_input(btn_state);
    // }
}