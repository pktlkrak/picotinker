#include "midi_controller.h"
#include "midi_usb.h"
#include "tusb.h"

#define MIDI_CHANNEL 0

#define TEST_NOTE 60
#define TEST_VELOCITY 127

static bool test_note_sent = false;

static void send_test_note(void) {
    midi_usb_note_on(MIDI_CHANNEL,TEST_NOTE,TEST_VELOCITY);
    midi_usb_note_off(MIDI_CHANNEL,TEST_NOTE,0);
}

void midi_controller_init(void) {
    tusb_init();
}

int count = 0;
void midi_controller_step(hil_button_state_t *btn_state) {
    (void)btn_state;
    tud_task();

    // if (!tud_mounted()) {
    //     test_note_sent = false;
    //     return;
    // }

    // if (!test_note_sent) {
    //     send_test_note();
    //     test_note_sent = true;
    // }

    midi_usb_note_on(MIDI_CHANNEL,count,TEST_VELOCITY);
    midi_usb_note_off(MIDI_CHANNEL,count,0);

    if(++count >= 128){
        count = 0;
    }    
}

