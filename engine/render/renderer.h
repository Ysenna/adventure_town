#pragma once

#include <vector>

#include <SDL3/SDL_render.h>
#include <tiled/tiled.h>

#include "engine/assets/asset_manager.h"
#include "engine/core/world.h"
#include "engine/render/camera.h"

namespace engine {

// Draws the world it is given, as seen through the camera it is given, using
// textures the asset manager has already loaded. It does not load or keep any
// game data.
class Renderer {
public:
    Renderer(SDL_Renderer& sdlRenderer, const AssetManager& assets)
        : sdlRenderer_(sdlRenderer), assets_(assets) {}

    // Draws one complete frame. The top-left corner of the map's bounding box is at
    // world position (0, 0).
    void render(const World& world, const Camera& camera);
    // Shows the drawn frame on screen.
    void present();

private:
    struct TilesetTexture {
        const tiled::Tileset& tileset;
        SDL_Texture& texture;
    };
    struct SpriteOptions {
        float opacity = 1.0f;
        SDL_FlipMode flip = SDL_FLIP_NONE;
    };

    void clear();
    // Works out where the world goes on screen for this frame.
    void updateView(const Camera& camera);
    void drawMap(const tiled::Map& map);
    void drawLayer(const tiled::Map& map, const tiled::TileLayer& layer,
                   const std::vector<TilesetTexture>& tilesets);
    // Takes the top-left corner of the tile's cell in world coordinates.
    void drawTile(const tiled::Map& map, const tiled::TileLayer& layer, const tiled::Tile& tile,
                  const TilesetTexture& source, SDL_FPoint cell);
    // Takes world coordinates. Sprites entirely off-screen are skipped.
    void drawSprite(SDL_Texture& texture, const SDL_FRect& source, const SDL_FRect& world,
                    const SpriteOptions& options);

    SDL_Renderer& sdlRenderer_;
    const AssetManager& assets_;
    // Set by updateView().
    float zoom_ = 1.0f;
    SDL_FPoint viewport_{0.0f, 0.0f};     // size of the drawing area in pixels
    SDL_FPoint worldOrigin_{0.0f, 0.0f};  // screen position of world (0, 0)
};

}  // namespace engine
