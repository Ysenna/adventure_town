#pragma once

// Reads maps made with the Tiled editor (https://www.mapeditor.org/).
//
//     const tiled::Map map = tiled::loadMap("assets/town.tmx");
//
// Supports finite isometric maps with CSV tile layers and tilesets that use a
// single image, either external (.tsx) or embedded in the map. Images are not
// loaded; only their paths are provided.
//
// This is not a complete Tiled reader: it covers what our maps use. Features not
// represented in the types below (e.g. layer tint, parallax, animations) are ignored.

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace tiled {

// A set of equally sized tiles cut from one image.
struct Tileset {
    std::uint32_t firstGid = 1;  // global id of this tileset's tile 0
    std::string name;
    std::filesystem::path imagePath;
    int tileWidth = 0;
    int tileHeight = 0;
    int tileCount = 0;
    int columns = 0;
    int margin = 0;
    int spacing = 0;
    int offsetX = 0;
    int offsetY = 0;

    bool contains(std::uint32_t gid) const {
        return gid >= firstGid && gid - firstGid < static_cast<std::uint32_t>(tileCount);
    }
};

struct Tile {
    std::uint32_t gid = 0;  // 0 means empty
    bool flipX = false;
    bool flipY = false;
};

struct TileLayer {
    std::string name;
    bool visible = true;
    float opacity = 1.0f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    std::vector<Tile> tiles;  // row by row, map width * height
};

struct Map {
    int width = 0;  // in tiles
    int height = 0;
    int tileWidth = 0;  // grid cell size in pixels
    int tileHeight = 0;
    std::vector<Tileset> tilesets;
    std::vector<TileLayer> layers;  // bottom to top
    // Parts of the file that were skipped because they are not supported.
    std::vector<std::string> warnings;

    float pixelWidth() const { return (width + height) * tileWidth / 2.0f; }
    float pixelHeight() const { return (width + height) * tileHeight / 2.0f; }
};

// Thrown when a map cannot be loaded. The message names the file and the problem.
class Error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Loads a .tmx file and the tilesets it refers to. Throws Error if a file is
// missing or invalid, or if the map is of an unsupported kind.
Map loadMap(const std::filesystem::path& tmxPath);

}  // namespace tiled
