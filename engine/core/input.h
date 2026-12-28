#pragma once

#include <bitset>

#include <SDL3/SDL_scancode.h>

namespace engine {

// What the player is doing, as of the last poll().
class Input {
public:
    void poll();

    // True for as long as the key is held.
    bool isDown(SDL_Scancode key) const;
    // True only in the frame in which the key went down.
    bool wasPressed(SDL_Scancode key) const { return pressed_[key]; }
    // Whole mouse wheel ticks scrolled in this frame; positive is up.
    int wheelTicks() const { return wheelTicks_; }
    // The window was closed or Ctrl+C was pressed in the terminal.
    bool quitRequested() const { return quitRequested_; }

private:
    std::bitset<SDL_SCANCODE_COUNT> pressed_;
    int wheelTicks_ = 0;
    bool quitRequested_ = false;
};

}  // namespace engine
