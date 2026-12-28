#include "engine/core/clock.h"

#include <algorithm>

#include <SDL3/SDL_timer.h>

namespace engine {
namespace {
// Longest frame time reported, in seconds. After a stall (e.g. the computer was
// suspended), things move by this much at most instead of jumping. Below 10 FPS
// the game slows down instead.
constexpr float kMaxFrameTime = 0.1f;
}  // namespace

float Clock::tick() {
    const Uint64 now = SDL_GetTicksNS();
    const Uint64 elapsed = previousTicks_ != 0 ? now - previousTicks_ : 0;
    previousTicks_ = now;
    return std::min(static_cast<float>(elapsed) / SDL_NS_PER_SECOND, kMaxFrameTime);
}

}  // namespace engine
