#pragma once

#include "engine/core/input.h"
#include "engine/core/world.h"
#include "engine/render/camera.h"

namespace engine {

// What a game implements to be run by Engine::run(). It is given everything it
// needs and never sees the engine itself.
class Game {
public:
    virtual ~Game() = default;

    // Advances the world and the camera by dt seconds.
    virtual void update(float dt, const Input& input) = 0;
    virtual const World& world() const = 0;
    // How the player currently sees the world.
    virtual const Camera& camera() const = 0;
};

}  // namespace engine
