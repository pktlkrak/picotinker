#pragma once
#include <stdbool.h>
#include <stdint.h>

bool midi_usb_note_on(uint8_t channel, uint8_t note, uint8_t velocity);
bool midi_usb_note_off(uint8_t channel, uint8_t note, uint8_t velocity);