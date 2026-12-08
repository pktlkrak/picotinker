#include "midi_usb.h"
#include "tusb.h"

#define MIDI_CABLE 0

#define MIDI_NOTE_OFF 0x80
#define MIDI_NOTE_ON  0x90

// MIDI bite format:
// 1sss cccc - status byte
// 0vvv vvvv - data byte
static bool send_message_1(uint8_t status, uint8_t channel, uint8_t data) {
    const uint8_t msg[2] = { status | (channel & 0x0F), data & 0x7F};
    return tud_midi_stream_write(MIDI_CABLE, msg, 2) == 2;
}

static bool send_message_2(uint8_t status, uint8_t channel, uint8_t data1, uint8_t data2) {
    const uint8_t msg[3] = { status | (channel & 0x0F), data1 & 0x7F, data2 & 0x7F };
    return tud_midi_stream_write(MIDI_CABLE, msg, 3) == 3;
}

bool midi_usb_note_on(uint8_t channel, uint8_t note, uint8_t velocity) {
    return send_message_2(MIDI_NOTE_ON,channel,note,velocity);
}

bool midi_usb_note_off(uint8_t channel, uint8_t note,uint8_t velocity) {
    return send_message_2(MIDI_NOTE_ON,channel,note,velocity);
}

