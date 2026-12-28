#pragma once

#include <memory>
#include <string>

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include "engine/assets/asset_manager.h"
#include "engine/core/clock.h"
#include "engine/core/game.h"
#include "engine/core/input.h"
#include "engine/render/renderer.h"

namespace engine {

struct EngineConfig {
    std::string title = "Game";
    int width = 1280;
    int height = 720;
};

// Owns the window and all engine parts, and runs the game loop.
class Engine {
public:
    explicit Engine(const EngineConfig& config);

    // The game loop; returns when the player quits.
    void run(Game& game);

    AssetManager& assets() { return assets_; }

private:
    struct SdlContext {
        SdlContext();
        ~SdlContext();
        SdlContext(const SdlContext&) = delete;
        SdlContext& operator=(const SdlContext&) = delete;
    };
    struct WindowDeleter {
        void operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }
    };
    struct SdlRendererDeleter {
        void operator()(SDL_Renderer* renderer) const { SDL_DestroyRenderer(renderer); }
    };

    using WindowPtr = std::unique_ptr<SDL_Window, WindowDeleter>;
    using SdlRendererPtr = std::unique_ptr<SDL_Renderer, SdlRendererDeleter>;

    static WindowPtr createWindow(const EngineConfig& config);
    static SdlRendererPtr createSdlRenderer(SDL_Window& window);

    // Each of these needs the ones above it, so the order matters.
    SdlContext sdl_;
    WindowPtr window_;
    SdlRendererPtr sdlRenderer_;
    AssetManager assets_;
    Renderer renderer_;

    Clock clock_;
    Input input_;
    bool running_ = true;
};

}  // namespace engine
