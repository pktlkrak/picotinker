#pragma once
#include "hil.h"

void midi_controller_init(void);

void midi_controller_step(hil_button_state_t *btn_state);