#include "game/camera_controller.h"

#include <algorithm>
#include <cmath>

#include <SDL3/SDL_scancode.h>

namespace {
constexpr float kScrollSpeed = 600.0f;  // screen pixels per second
constexpr float kMinZoom = 0.5f;
constexpr float kMaxZoom = 4.0f;
// Zooming in powers of two keeps pixel art evenly scaled.
constexpr float kZoomFactor = 2.0f;
}  // namespace

void CameraController::update(engine::Camera& camera, float dt, const engine::Input& input) {
    const float factor = std::pow(kZoomFactor, static_cast<float>(input.wheelTicks()));
    camera.zoom = std::clamp(camera.zoom * factor, kMinZoom, kMaxZoom);

    const auto held = [&input](SDL_Scancode a, SDL_Scancode b) {
        return input.isDown(a) || input.isDown(b);
    };
    const float step = kScrollSpeed * dt / camera.zoom;
    if (held(SDL_SCANCODE_A, SDL_SCANCODE_LEFT)) camera.center.x -= step;
    if (held(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT)) camera.center.x += step;
    if (held(SDL_SCANCODE_W, SDL_SCANCODE_UP)) camera.center.y -= step;
    if (held(SDL_SCANCODE_S, SDL_SCANCODE_DOWN)) camera.center.y += step;
}
