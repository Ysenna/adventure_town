#include "game/adventure_town.h"

#include <utility>

AdventureTown::AdventureTown(tiled::Map map) : world_{.map = std::move(map)} {
    camera_.center = {world_.map.pixelWidth() / 2, world_.map.pixelHeight() / 2};
}

void AdventureTown::update(float dt, const engine::Input& input) {
    cameraController_.update(camera_, dt, input);
}
