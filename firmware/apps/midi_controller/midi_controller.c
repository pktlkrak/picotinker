#include "midi_controller.h"
#include "tusb.h"

#define MIDI_CABLE 0
#define MIDI_CHANNEL 0
#define MIDI_NOTE_ON 0x90
#define MIDI_NOTE_OFF 0x80
#define TEST_NOTE 60
#define TEST_VELOCITY 127

static bool test_note_sent = false;

static void send_test_note(void) {
    const uint8_t note_on[3] = {MIDI_NOTE_ON | MIDI_CHANNEL, TEST_NOTE, TEST_VELOCITY};
    const uint8_t note_off[3] = {MIDI_NOTE_OFF | MIDI_CHANNEL, TEST_NOTE, 0};

    tud_midi_stream_write(MIDI_CABLE, note_on, sizeof(note_on));
    tud_midi_stream_write(MIDI_CABLE, note_off, sizeof(note_off));
}

void midi_controller_init(void) {
    tusb_init();
}

void midi_controller_step(hil_button_state_t *btn_state) {
    (void)btn_state;
    tud_task();

    if (!tud_mounted()) {
        test_note_sent = false;
        return;
    }

    if (!test_note_sent) {
        send_test_note();
        test_note_sent = true;
    }
}

