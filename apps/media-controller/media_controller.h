#pragma once
#include "hil.h"

void media_controller_init(void);

void media_controller_step(hil_button_state_t *btn_state);
