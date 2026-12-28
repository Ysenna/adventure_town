#pragma once

#include "engine/core/input.h"
#include "engine/render/camera.h"

// Lets the player operate the camera: WASD/arrows scroll, the mouse wheel zooms.
class CameraController {
public:
    // dt is in seconds.
    void update(engine::Camera& camera, float dt, const engine::Input& input);
};
