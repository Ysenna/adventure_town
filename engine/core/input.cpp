#include "engine/core/input.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>

namespace engine {

void Input::poll() {
    pressed_.reset();
    wheelTicks_ = 0;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            quitRequested_ = true;
        } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            pressed_.set(event.key.scancode);
        } else if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            // Touchpads send many small fractions; SDL adds them up to whole ticks for us.
            wheelTicks_ += event.wheel.integer_y;
        }
    }
}

bool Input::isDown(SDL_Scancode key) const { return SDL_GetKeyboardState(nullptr)[key]; }

}  // namespace engine
