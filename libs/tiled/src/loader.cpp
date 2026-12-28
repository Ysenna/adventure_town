#include "tiled/tiled.h"

#include <charconv>
#include <cstring>
#include <string>
#include <string_view>

#include <tinyxml2.h>

namespace tiled {
namespace {

namespace fs = std::filesystem;
using tinyxml2::XMLElement;

// Tiled stores flip/rotation flags in the top bits of each global tile id.
constexpr std::uint32_t kFlipXFlag = 0x80000000;
constexpr std::uint32_t kFlipYFlag = 0x40000000;
constexpr std::uint32_t kFlipDiagonalFlag = 0x20000000;
constexpr std::uint32_t kAllFlagsMask = 0xF0000000;

[[noreturn]] void fail(const fs::path& file, const std::string& message) {
    throw Error(file.string() + ": " + message);
}

const XMLElement& loadRoot(tinyxml2::XMLDocument& doc, const fs::path& file, const char* name) {
    if (doc.LoadFile(file.string().c_str()) != tinyxml2::XML_SUCCESS) {
        fail(file, doc.ErrorStr());
    }
    const XMLElement* root = doc.FirstChildElement(name);
    if (!root) {
        fail(file, std::string("missing <") + name + "> element");
    }
    return *root;
}

int requirePositive(const XMLElement& element, const char* attribute, const fs::path& file) {
    const int value = element.IntAttribute(attribute, 0);
    if (value <= 0) {
        fail(file, std::string("<") + element.Name() + "> needs a positive '" + attribute + "'");
    }
    return value;
}

Tileset parseTileset(const XMLElement& element, const fs::path& file) {
    Tileset tileset;
    if (const char* name = element.Attribute("name")) {
        tileset.name = name;
    }
    const XMLElement* image = element.FirstChildElement("image");
    if (!image || !image->Attribute("source")) {
        fail(file, "tileset '" + tileset.name + "' has no single image (collections of images "
                   "are not supported)");
    }
    tileset.imagePath = file.parent_path() / image->Attribute("source");
    tileset.tileWidth = requirePositive(element, "tilewidth", file);
    tileset.tileHeight = requirePositive(element, "tileheight", file);
    tileset.tileCount = requirePositive(element, "tilecount", file);
    tileset.columns = requirePositive(element, "columns", file);
    tileset.margin = element.IntAttribute("margin", 0);
    tileset.spacing = element.IntAttribute("spacing", 0);
    if (const XMLElement* offset = element.FirstChildElement("tileoffset")) {
        tileset.offsetX = offset->IntAttribute("x", 0);
        tileset.offsetY = offset->IntAttribute("y", 0);
    }
    return tileset;
}

Tileset loadTileset(const XMLElement& reference, const fs::path& mapFile) {
    Tileset tileset;
    if (const char* source = reference.Attribute("source")) {
        const fs::path file = mapFile.parent_path() / source;
        tinyxml2::XMLDocument doc;
        tileset = parseTileset(loadRoot(doc, file, "tileset"), file);
    } else {
        tileset = parseTileset(reference, mapFile);
    }
    tileset.firstGid = static_cast<std::uint32_t>(requirePositive(reference, "firstgid", mapFile));
    return tileset;
}

std::vector<Tile> parseCsv(std::string_view csv, std::size_t expected, const fs::path& file) {
    std::vector<Tile> tiles;
    tiles.reserve(expected);

    const char* it = csv.data();
    const char* const end = it + csv.size();
    while (true) {
        while (it != end && std::strchr(", \t\r\n", *it)) {
            ++it;
        }
        if (it == end) {
            break;
        }
        std::uint32_t raw = 0;
        const auto [next, error] = std::from_chars(it, end, raw);
        if (error != std::errc{}) {
            fail(file, "invalid tile id in CSV data");
        }
        if (raw & kFlipDiagonalFlag) {
            fail(file, "rotated tiles are not supported");
        }
        tiles.push_back({.gid = raw & ~kAllFlagsMask,
                         .flipX = (raw & kFlipXFlag) != 0,
                         .flipY = (raw & kFlipYFlag) != 0});
        it = next;
    }

    if (tiles.size() != expected) {
        fail(file, "layer has " + std::to_string(tiles.size()) + " tiles, expected " +
                       std::to_string(expected));
    }
    return tiles;
}

TileLayer parseLayer(const XMLElement& element, const Map& map, const fs::path& file) {
    TileLayer layer;
    if (const char* name = element.Attribute("name")) {
        layer.name = name;
    }
    layer.visible = element.BoolAttribute("visible", true);
    layer.opacity = element.FloatAttribute("opacity", 1.0f);
    layer.offsetX = element.FloatAttribute("offsetx", 0.0f);
    layer.offsetY = element.FloatAttribute("offsety", 0.0f);

    const XMLElement* data = element.FirstChildElement("data");
    if (!data || !data->Attribute("encoding", "csv")) {
        fail(file, "layer '" + layer.name + "' is not CSV encoded; set Map > Map Properties > "
                   "Tile Layer Format to CSV in Tiled");
    }
    const char* text = data->GetText();
    layer.tiles = parseCsv(text ? text : "",
                           static_cast<std::size_t>(map.width) * map.height, file);
    return layer;
}

}  // namespace

Map loadMap(const fs::path& tmxPath) {
    tinyxml2::XMLDocument doc;
    const XMLElement& root = loadRoot(doc, tmxPath, "map");

    if (!root.Attribute("orientation", "isometric")) {
        fail(tmxPath, "only isometric maps are supported");
    }
    if (root.BoolAttribute("infinite", false)) {
        fail(tmxPath, "infinite maps are not supported");
    }

    Map map;
    map.width = requirePositive(root, "width", tmxPath);
    map.height = requirePositive(root, "height", tmxPath);
    map.tileWidth = requirePositive(root, "tilewidth", tmxPath);
    map.tileHeight = requirePositive(root, "tileheight", tmxPath);

    for (const XMLElement* child = root.FirstChildElement(); child;
         child = child->NextSiblingElement()) {
        const std::string_view name = child->Name();
        if (name == "tileset") {
            map.tilesets.push_back(loadTileset(*child, tmxPath));
        } else if (name == "layer") {
            map.layers.push_back(parseLayer(*child, map, tmxPath));
        } else if (name == "objectgroup" || name == "imagelayer" || name == "group") {
            map.warnings.push_back(tmxPath.string() + ": skipping unsupported <" +
                                   child->Name() + ">");
        }
    }
    return map;
}

}  // namespace tiled
