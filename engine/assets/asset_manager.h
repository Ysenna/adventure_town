#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>

#include <SDL3/SDL_render.h>
#include <tiled/tiled.h>

namespace engine {

// Loads everything that comes from the assets directory, and owns the textures.
class AssetManager {
public:
    AssetManager(SDL_Renderer& sdlRenderer, std::filesystem::path directory);

    // Loads a Tiled map, and the textures needed to draw it. The path is relative
    // to the assets directory. Throws std::runtime_error if anything cannot be loaded.
    tiled::Map loadMap(const std::filesystem::path& relativePath);

    // Returns a texture that was loaded earlier, e.g. for a tileset's imagePath.
    // Throws std::runtime_error if it was not.
    SDL_Texture& texture(const std::filesystem::path& imagePath) const;

private:
    struct TextureDeleter {
        void operator()(SDL_Texture* texture) const { SDL_DestroyTexture(texture); }
    };
    using TexturePtr = std::unique_ptr<SDL_Texture, TextureDeleter>;

    // Does nothing if the image is already loaded.
    void loadTexture(const std::filesystem::path& pngPath);

    SDL_Renderer& sdlRenderer_;
    std::filesystem::path directory_;
    std::unordered_map<std::string, TexturePtr> textures_;  // by path
};

}  // namespace engine
