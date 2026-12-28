#include <cstdlib>
#include <exception>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_main.h>

#include "engine/core/engine.h"
#include "game/adventure_town.h"

namespace {
constexpr const char* kWindowTitle = "Adventure Town";
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
constexpr const char* kMapFile = "test_map.tmx";
}  // namespace

int main(int, char**) {
    try {
        engine::Engine engine(
            {.title = kWindowTitle, .width = kWindowWidth, .height = kWindowHeight});
        AdventureTown game(engine.assets().loadMap(kMapFile));
        engine.run(game);
    } catch (const std::exception& error) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", error.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
