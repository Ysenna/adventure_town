#pragma once

#include <SDL3/SDL_stdinc.h>

namespace engine {

class Clock {
public:
    // Returns the seconds since the last call; 0 the first time.
    float tick();

private:
    Uint64 previousTicks_ = 0;
};

}  // namespace engine
