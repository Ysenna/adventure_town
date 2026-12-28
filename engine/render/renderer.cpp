#include "engine/render/renderer.h"

#include <algorithm>
#include <cmath>

#include <SDL3/SDL.h>

namespace engine {
namespace {
constexpr SDL_Color kBackgroundColor{24, 24, 32, 255};
}  // namespace

void Renderer::clear() {
    SDL_SetRenderDrawColor(&sdlRenderer_, kBackgroundColor.r, kBackgroundColor.g,
                           kBackgroundColor.b, kBackgroundColor.a);
    SDL_RenderClear(&sdlRenderer_);
}

void Renderer::updateView(const Camera& camera) {
    int width = 0;
    int height = 0;
    SDL_GetCurrentRenderOutputSize(&sdlRenderer_, &width, &height);
    viewport_ = {static_cast<float>(width), static_cast<float>(height)};

    zoom_ = camera.zoom;
    // Snapped to whole pixels to avoid seams between tiles.
    worldOrigin_ = {std::round(viewport_.x / 2 - camera.center.x * zoom_),
                    std::round(viewport_.y / 2 - camera.center.y * zoom_)};
}

void Renderer::render(const World& world, const Camera& camera) {
    updateView(camera);
    clear();
    drawMap(world.map);
}

void Renderer::present() { SDL_RenderPresent(&sdlRenderer_); }

void Renderer::drawMap(const tiled::Map& map) {
    std::vector<TilesetTexture> tilesets;
    for (const tiled::Tileset& tileset : map.tilesets) {
        tilesets.push_back({tileset, assets_.texture(tileset.imagePath)});
    }
    for (const tiled::TileLayer& layer : map.layers) {
        if (layer.visible) {
            drawLayer(map, layer, tilesets);
        }
    }
}

void Renderer::drawLayer(const tiled::Map& map, const tiled::TileLayer& layer,
                         const std::vector<TilesetTexture>& tilesets) {
    const float halfWidth = map.tileWidth / 2.0f;
    const float halfHeight = map.tileHeight / 2.0f;

    // Go diagonal by diagonal (constant x + y), which is one screen row at a
    // time from back to front, so nearer tiles overlap those behind them.
    for (int diagonal = 0; diagonal < map.width + map.height - 1; ++diagonal) {
        const int firstX = std::max(0, diagonal - map.height + 1);
        const int lastX = std::min(diagonal, map.width - 1);
        for (int x = firstX; x <= lastX; ++x) {
            const int y = diagonal - x;
            const tiled::Tile& tile = layer.tiles[static_cast<std::size_t>(y) * map.width + x];
            const auto source = std::find_if(
                tilesets.begin(), tilesets.end(),
                [&tile](const TilesetTexture& entry) { return entry.tileset.contains(tile.gid); });
            if (source == tilesets.end()) {
                continue;  // empty cell, or an id no tileset defines
            }
            const SDL_FPoint cell{(x - y + map.height - 1) * halfWidth, diagonal * halfHeight};
            drawTile(map, layer, tile, *source, cell);
        }
    }
}

void Renderer::drawTile(const tiled::Map& map, const tiled::TileLayer& layer,
                        const tiled::Tile& tile, const TilesetTexture& source, SDL_FPoint cell) {
    const tiled::Tileset& tileset = source.tileset;
    const int id = static_cast<int>(tile.gid - tileset.firstGid);
    const int column = id % tileset.columns;
    const int row = id / tileset.columns;
    const float width = static_cast<float>(tileset.tileWidth);
    const float height = static_cast<float>(tileset.tileHeight);

    const SDL_FRect image{
        static_cast<float>(tileset.margin + column * (tileset.tileWidth + tileset.spacing)),
        static_cast<float>(tileset.margin + row * (tileset.tileHeight + tileset.spacing)), width,
        height};
    // Like Tiled, align tiles to the bottom of the cell; taller ones stick out upwards.
    const SDL_FRect world{cell.x + tileset.offsetX + layer.offsetX,
                          cell.y + map.tileHeight - height + tileset.offsetY + layer.offsetY,
                          width, height};

    const int flip = (tile.flipX ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE) |
                     (tile.flipY ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE);
    drawSprite(source.texture, image, world,
               {.opacity = layer.opacity, .flip = static_cast<SDL_FlipMode>(flip)});
}

void Renderer::drawSprite(SDL_Texture& texture, const SDL_FRect& source, const SDL_FRect& world,
                          const SpriteOptions& options) {
    const SDL_FRect screen{world.x * zoom_ + worldOrigin_.x, world.y * zoom_ + worldOrigin_.y,
                           world.w * zoom_, world.h * zoom_};

    if (screen.x >= viewport_.x || screen.y >= viewport_.y || screen.x + screen.w <= 0 ||
        screen.y + screen.h <= 0) {
        return;
    }

    SDL_SetTextureAlphaModFloat(&texture, options.opacity);
    SDL_RenderTextureRotated(&sdlRenderer_, &texture, &source, &screen, 0.0, nullptr,
                             options.flip);
}

}  // namespace engine
