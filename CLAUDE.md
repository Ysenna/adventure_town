# adventure_town

## Coding style

### Naming

- Constants: `k` followed by `PascalCase` (`kMaxFrameTime`).
- Types: `PascalCase` (`AssetManager`).
- Functions, variables and public struct fields: `camelCase` (`loadTiledMap`, `tileWidth`).
- Private member variables: `camelCase` with a trailing underscore (`running_`).
- Files and namespaces: `snake_case` (`asset_manager.h`).

### Constants

- Give every meaningful number, color, file name or other fixed value a named
  constant. Plain values are fine where a name adds nothing: zeros, halving, and
  defaults of named fields (`float opacity = 1.0f`).
- Use `constexpr`, in an anonymous namespace at the top of the `.cpp` that uses it.
- If the value isn't self-explanatory, comment its unit or why it was chosen.

### Structure

- The engine runs the game through the `engine::Game` interface and knows nothing else about
  it. The game is given only what it needs (`dt`, `Input`, plain data), never the `Engine`.
- Libraries in `libs/` are standalone: they never include engine, game or SDL code, and
  they report problems to the caller instead of logging. Each has its own CMake target
  and namespace, public headers in `include/<name>/` and everything else in `src/`.
- `Engine::run()` is the game loop, and `running_` is its only condition. Anything that ends
  the game (closing the window, Ctrl+C, Esc) sets `running_ = false`. Each frame: measure
  the elapsed time, poll input, update the game, render, present.
- Each part has one job:
  - `AssetManager` loads all assets and owns shared resources such as textures.
  - The game class (`AdventureTown`) holds the state of the game world (`World`) and the
    `Camera`, and changes them in `update()`. It may use engine parts such as collisions,
    but knows nothing about drawing, assets or the loop.
  - `CameraController`, owned by the game class, moves the `Camera` in response to input.
    `Camera` itself is plain data.
  - `Renderer` only draws the world it is given, through the camera it is given, using
    textures from the `AssetManager`. It never reads input, loads anything or keeps game
    data.
- A function does what its name says, with no hidden extra jobs.
- Don't hide an important call inside another call's arguments. Store the result in
  a named variable first:

  ```cpp
  const float dt = clock_.tick();
  game.update(dt, input_);
  ```

### Language

- C++20. Code must compile without warnings under `-Wall -Wextra`.
- Manage resources with RAII (`std::unique_ptr` with a deleter for SDL objects); no
  manual cleanup calls in game code.
- Report failures by throwing `std::runtime_error` with a message that names the file
  or operation. `main` catches, logs and exits.
- Comments explain why, not what the code already says.

### Formatting

- 4 spaces, no tabs; lines up to 100 characters; opening brace on the same line.
- Headers start with `#pragma once`.
- Include order, separated by blank lines: the file's own header, standard library,
  third-party, project headers (with full paths, `"engine/render/camera.h"`).
