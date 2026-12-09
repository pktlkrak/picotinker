#include "media_controller.h"
#include "hid_usb.h"
#include <stdbool.h>
#include <stdio.h>

int count = 0;

void media_controller_init(void) {
    hid_usb_init();
}

void media_controller_step(hil_button_state_t *btn_state) {
    hid_usb_task();

    if(hid_usb_ready()) {
        if (count <= 20000){
            if (count == 0) hid_usb_set_key(MEDIA_KEY_PLAY_PAUSE);
            if (count == 5000) hid_usb_set_key(MEDIA_KEY_NONE);
            if (count == 10000) hid_usb_set_key(MEDIA_KEY_VOLUME_UP);
            if (count == 15000) hid_usb_set_key(MEDIA_KEY_VOLUME_DOWN);
            if (count == 20000) hid_usb_set_key(MEDIA_KEY_NONE);
            count++;
        } else {
            count = 0;
        }

    }
}