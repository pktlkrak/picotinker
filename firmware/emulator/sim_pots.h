#pragma once
#include "../hil/hil.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>

// Simulation of the two rotary potentiometers and the slider.
//
// Keyboard (hold; Shift = fine adjustment, 4x slower):
//   Q / E  - pot1 down / up
//   Z / C  - pot2 down / up
//   F / R  - slider down / up
//   Tab    - show / hide the on-screen control panel
// Mouse (panel in the top right corner of the window):
//   drag a bar   - set the value
//   wheel on bar - change the value in steps

typedef enum {
    SIM_POT_1 = 0,
    SIM_POT_2 = 1,
    SIM_POT_3 = 2, // slider
    SIM_POT_COUNT
} sim_pot_id_t;

void sim_pots_init(SDL_Renderer *renderer);

// Feed every SDL event here; ignores events it does not use.
void sim_pots_handle_event(const SDL_Event *event);

// Call once per frame, after all events were processed.
void sim_pots_update(void);

// Draws the control panel on top of the emulated display.
void sim_pots_render(SDL_Renderer *renderer, int window_size_x,
                     int window_size_y);

potentiometer_state_t sim_pots_get(sim_pot_id_t id);
