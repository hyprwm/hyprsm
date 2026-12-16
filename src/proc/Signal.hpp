#pragma once

#include <cstdint>

namespace Proc {
    // asks it to quit. False if it couldn't be asked, e.g. it's someone else's
    bool terminate(int32_t pid);

    // can't be ignored
    bool kill(int32_t pid);

    // stops it until it's resumed
    bool suspend(int32_t pid);
    bool resume(int32_t pid);

    // by changing its niceness by -delta, so a positive one is more of it. Raising it takes privileges
    bool changePriority(int32_t pid, int delta);
}
