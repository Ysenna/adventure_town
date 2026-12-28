#pragma once

#include <SDL3/SDL_rect.h>

namespace engine {

// Which part of the world is shown. Plain data: the game moves it, the renderer
// looks through it.
struct Camera {
    SDL_FPoint center{0.0f, 0.0f};  // world position shown mid-screen
    float zoom = 1.0f;              // screen pixels per world pixel
};

}  // namespace engine
