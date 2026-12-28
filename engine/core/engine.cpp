#include "engine/core/engine.h"

#include <filesystem>
#include <stdexcept>
#include <string>

#include <SDL3/SDL.h>

namespace engine {
namespace {
constexpr const char* kAssetDirectory = "assets";
constexpr int kVsyncInterval = 1;  // show a new frame on every screen refresh

// The assets directory is next to the executable.
std::filesystem::path assetDirectory() {
    const char* base = SDL_GetBasePath();
    return std::filesystem::path(base ? base : "") / kAssetDirectory;
}
}  // namespace

Engine::SdlContext::SdlContext() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
    }
}

Engine::SdlContext::~SdlContext() { SDL_Quit(); }

Engine::Engine(const EngineConfig& config)
    : window_(createWindow(config)),
      sdlRenderer_(createSdlRenderer(*window_)),
      assets_(*sdlRenderer_, assetDirectory()),
      renderer_(*sdlRenderer_, assets_) {}

Engine::WindowPtr Engine::createWindow(const EngineConfig& config) {
    WindowPtr window(SDL_CreateWindow(config.title.c_str(), config.width, config.height,
                                      SDL_WINDOW_RESIZABLE));
    if (!window) {
        throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
    }
    return window;
}

Engine::SdlRendererPtr Engine::createSdlRenderer(SDL_Window& window) {
    SdlRendererPtr renderer(SDL_CreateRenderer(&window, nullptr));
    if (!renderer) {
        throw std::runtime_error(std::string("SDL_CreateRenderer failed: ") + SDL_GetError());
    }
    if (!SDL_SetRenderVSync(renderer.get(), kVsyncInterval)) {
        SDL_Log("VSync unavailable: %s", SDL_GetError());
    }
    return renderer;
}

void Engine::run(Game& game) {
    while (running_) {
        const float dt = clock_.tick();  // seconds since the previous frame

        input_.poll();
        if (input_.quitRequested() || input_.wasPressed(SDL_SCANCODE_ESCAPE)) {
            running_ = false;
        }

        game.update(dt, input_);

        renderer_.render(game.world(), game.camera());
        renderer_.present();
    }
}

}  // namespace engine
