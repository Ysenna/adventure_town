#include "engine/assets/asset_manager.h"

#include <stdexcept>
#include <utility>

#include <SDL3/SDL.h>

namespace engine {
namespace {
// The same for every way of writing a path, e.g. "a/../b.png" and "b.png".
std::string textureKey(const std::filesystem::path& path) {
    return path.lexically_normal().string();
}
}  // namespace

AssetManager::AssetManager(SDL_Renderer& sdlRenderer, std::filesystem::path directory)
    : sdlRenderer_(sdlRenderer), directory_(std::move(directory)) {}

tiled::Map AssetManager::loadMap(const std::filesystem::path& relativePath) {
    tiled::Map map = tiled::loadMap(directory_ / relativePath);
    for (const std::string& warning : map.warnings) {
        SDL_Log("%s", warning.c_str());
    }
    for (const tiled::Tileset& tileset : map.tilesets) {
        loadTexture(tileset.imagePath);
    }
    return map;
}

SDL_Texture& AssetManager::texture(const std::filesystem::path& imagePath) const {
    const auto found = textures_.find(textureKey(imagePath));
    if (found == textures_.end()) {
        throw std::runtime_error("Texture was not loaded: " + imagePath.string());
    }
    return *found->second;
}

void AssetManager::loadTexture(const std::filesystem::path& pngPath) {
    const std::string key = textureKey(pngPath);
    if (textures_.contains(key)) {
        return;
    }

    SDL_Surface* surface = SDL_LoadPNG(pngPath.string().c_str());
    if (!surface) {
        throw std::runtime_error("Cannot load " + pngPath.string() + ": " + SDL_GetError());
    }
    TexturePtr texture(SDL_CreateTextureFromSurface(&sdlRenderer_, surface));
    SDL_DestroySurface(surface);
    if (!texture) {
        throw std::runtime_error("Cannot create texture for " + pngPath.string() + ": " +
                                 SDL_GetError());
    }
    // Keep pixel art crisp when zoomed.
    SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_NEAREST);
    textures_.emplace(key, std::move(texture));
}

}  // namespace engine
