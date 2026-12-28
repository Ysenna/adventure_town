# adventure_town

Loads a [Tiled](https://www.mapeditor.org/) map and renders it with SDL3.

## Build and run

Needs CMake 3.24+ and a C++20 compiler. SDL3 (3.4+) and tinyxml2 are downloaded
if they are not installed.

```sh
cmake -B build -G Ninja
cmake --build build
./build/adventure_town
```

Controls: WASD/arrows move the camera, mouse wheel zooms, Esc quits.

## Structure

- `libs/tiled` - standalone library that reads Tiled maps; its interface is `tiled/tiled.h`
- `engine/core` - `Engine` (window, game loop), `Clock`, `Input`, `World` and the `Game` interface
- `engine/assets` - `AssetManager` loads maps and textures
- `engine/render` - `Renderer` draws the `World` it is given, seen through a `Camera`
- `game` - `AdventureTown`, the game itself: holds and updates the world; its `CameraController` moves the camera
- `assets` - maps and tilesets
