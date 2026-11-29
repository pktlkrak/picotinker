#include "sim_pots.h"

#include "debug_text.h"
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_timer.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

// ---- Tuning knobs --------------------------------------------------------
#define SIM_KEY_SPEED 160.0f  // value units per second while a key is held
#define SIM_FINE_DIVIDER 4.0f // Shift divides the key speed by this
#define SIM_WHEEL_STEP 8.0f   // value units per mouse wheel notch

#define PANEL_MARGIN 12
#define BAR_WIDTH 28
#define BAR_HEIGHT 160
#define BAR_GAP 14
#define BAR_HIT_PADDING 6 // makes the bars easier to grab

static const float initial_values[SIM_POT_COUNT] = {128.0f, 128.0f, 0.0f};
static const char *const labels[SIM_POT_COUNT] = {"P1", "P2", "SL"};
// Keys that decrease / increase each control.
static const SDL_Keycode keys_down[SIM_POT_COUNT] = {SDLK_Q, SDLK_Z, SDLK_F};
static const SDL_Keycode keys_up[SIM_POT_COUNT] = {SDLK_E, SDLK_C, SDLK_R};
// --------------------------------------------------------------------------

static SDL_Renderer *sim_renderer = NULL;
static float values[SIM_POT_COUNT]; // 0.0 .. 255.0
static bool key_down_held[SIM_POT_COUNT];
static bool key_up_held[SIM_POT_COUNT];
static bool panel_visible = true;
static int dragged_bar = -1;
static int panel_window_size_x = 720;
static uint64_t last_update_ms = 0;

static float clamp_value(float v) {
    if (v < 0.0f)
        return 0.0f;
    if (v > (float)HIL_POT_MAX)
        return (float)HIL_POT_MAX;
    return v;
}

static void set_value(int id, float v) {
    float old = values[id];
    values[id] = clamp_value(v);
    // When the panel is hidden there is no other feedback, so show a toast.
    if (!panel_visible && (int)(old + 0.5f) != (int)(values[id] + 0.5f)) {
        window_debug_text_show("%s: %d", labels[id], (int)(values[id] + 0.5f));
    }
}

static SDL_FRect bar_rect(int id) {
    float total = SIM_POT_COUNT * BAR_WIDTH + (SIM_POT_COUNT - 1) * BAR_GAP;
    float x0 = (float)panel_window_size_x - PANEL_MARGIN - total;
    SDL_FRect rect = {.x = x0 + id * (BAR_WIDTH + BAR_GAP),
                      .y = PANEL_MARGIN + 12,
                      .w = BAR_WIDTH,
                      .h = BAR_HEIGHT};
    return rect;
}

// Returns the bar under the point, or -1.
static int bar_at(float x, float y) {
    for (int i = 0; i < SIM_POT_COUNT; i++) {
        SDL_FRect r = bar_rect(i);
        if (x >= r.x - BAR_HIT_PADDING && x <= r.x + r.w + BAR_HIT_PADDING &&
            y >= r.y - BAR_HIT_PADDING && y <= r.y + r.h + BAR_HIT_PADDING) {
            return i;
        }
    }
    return -1;
}

static void set_from_mouse_y(int id, float y) {
    SDL_FRect r = bar_rect(id);
    float ratio = 1.0f - (y - r.y) / r.h; // top of the bar = maximum
    set_value(id, ratio * (float)HIL_POT_MAX);
}

// Window coordinates (points) -> render coordinates (pixels on HiDPI).
static void to_render_coords(float wx, float wy, float *rx, float *ry) {
    *rx = wx;
    *ry = wy;
    if (sim_renderer) {
        SDL_RenderCoordinatesFromWindow(sim_renderer, wx, wy, rx, ry);
    }
}

void sim_pots_init(SDL_Renderer *renderer) {
    sim_renderer = renderer;
    for (int i = 0; i < SIM_POT_COUNT; i++) {
        values[i] = initial_values[i];
    }
    last_update_ms = SDL_GetTicks();
}

void sim_pots_handle_event(const SDL_Event *event) {
    float x, y;
    switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: {
        bool pressed = event->type == SDL_EVENT_KEY_DOWN;
        if (pressed && !event->key.repeat && event->key.key == SDLK_TAB) {
            panel_visible = !panel_visible;
        }
        for (int i = 0; i < SIM_POT_COUNT; i++) {
            if (event->key.key == keys_down[i])
                key_down_held[i] = pressed;
            if (event->key.key == keys_up[i])
                key_up_held[i] = pressed;
        }
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (event->button.button != SDL_BUTTON_LEFT || !panel_visible)
            break;
        to_render_coords(event->button.x, event->button.y, &x, &y);
        dragged_bar = bar_at(x, y);
        if (dragged_bar >= 0)
            set_from_mouse_y(dragged_bar, y);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (dragged_bar >= 0) {
            to_render_coords(event->motion.x, event->motion.y, &x, &y);
            set_from_mouse_y(dragged_bar, y);
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (event->button.button == SDL_BUTTON_LEFT)
            dragged_bar = -1;
        break;
    case SDL_EVENT_MOUSE_WHEEL: {
        if (!panel_visible)
            break;
        to_render_coords(event->wheel.mouse_x, event->wheel.mouse_y, &x, &y);
        int id = bar_at(x, y);
        if (id >= 0) {
            float direction =
                event->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.0f : 1.0f;
            set_value(id, values[id] + direction * event->wheel.y *
                                           SIM_WHEEL_STEP);
        }
        break;
    }
    }
}

void sim_pots_update(void) {
    uint64_t now = SDL_GetTicks();
    float dt = (float)(now - last_update_ms) / 1000.0f;
    last_update_ms = now;

    SDL_Keymod mods = SDL_GetModState();
    float speed = SIM_KEY_SPEED;
    if (mods & SDL_KMOD_SHIFT)
        speed /= SIM_FINE_DIVIDER;

    for (int i = 0; i < SIM_POT_COUNT; i++) {
        float delta = 0.0f;
        if (key_up_held[i])
            delta += speed * dt;
        if (key_down_held[i])
            delta -= speed * dt;
        if (delta != 0.0f)
            set_value(i, values[i] + delta);
    }
}

potentiometer_state_t sim_pots_get(sim_pot_id_t id) {
    if (id < 0 || id >= SIM_POT_COUNT)
        return 0;
    return (potentiometer_state_t)(values[id] + 0.5f);
}

void sim_pots_render(SDL_Renderer *renderer, int window_size_x,
                     int window_size_y) {
    (void)window_size_y;
    panel_window_size_x = window_size_x;
    if (!panel_visible)
        return;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Panel background
    SDL_FRect first = bar_rect(0);
    SDL_FRect last = bar_rect(SIM_POT_COUNT - 1);
    SDL_FRect panel = {.x = first.x - 8,
                       .y = first.y - 20,
                       .w = (last.x + last.w) - first.x + 16,
                       .h = BAR_HEIGHT + 52};
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_RenderFillRect(renderer, &panel);

    for (int i = 0; i < SIM_POT_COUNT; i++) {
        SDL_FRect r = bar_rect(i);
        int value = sim_pots_get((sim_pot_id_t)i);

        // Track
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 220);
        SDL_RenderFillRect(renderer, &r);

        // Fill (grows from the bottom)
        float fill_h = r.h * (float)value / (float)HIL_POT_MAX;
        SDL_FRect fill = {.x = r.x, .y = r.y + r.h - fill_h, .w = r.w,
                          .h = fill_h};
        if (i == SIM_POT_3)
            SDL_SetRenderDrawColor(renderer, 240, 170, 40, 255); // slider
        else
            SDL_SetRenderDrawColor(renderer, 60, 170, 240, 255); // rotary
        SDL_RenderFillRect(renderer, &fill);

        // Border (highlighted while dragged)
        if (i == dragged_bar)
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        else
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 255);
        SDL_RenderRect(renderer, &r);

        // Label above, value below
        char text[8];
        snprintf(text, sizeof(text), "%3d", value);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDebugText(renderer, r.x + 6, r.y - 14, labels[i]);
        SDL_RenderDebugText(renderer, r.x + 2, r.y + r.h + 6, text);
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}
