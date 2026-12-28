#pragma once

#include <tiled/tiled.h>

namespace engine {

// The state of the game world: plain data, changed by the game and drawn by the
// renderer.
struct World {
    tiled::Map map;
};

}  // namespace engine
