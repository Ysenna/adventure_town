#pragma once

#include <tiled/tiled.h>

#include "engine/core/game.h"
#include "game/camera_controller.h"

// Holds the state of the game world and the camera, and changes them. Knows
// nothing about drawing, asset loading or the game loop.
class AdventureTown : public engine::Game {
public:
    explicit AdventureTown(tiled::Map map);

    void update(float dt, const engine::Input& input) override;
    const engine::World& world() const override { return world_; }
    const engine::Camera& camera() const override { return camera_; }

private:
    engine::World world_;
    engine::Camera camera_;
    CameraController cameraController_;
};
