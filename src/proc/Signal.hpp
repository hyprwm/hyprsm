#pragma once

#include <cstdint>

namespace Proc {
    // asks it to quit. False if it couldn't be asked, e.g. it's someone else's
    bool terminate(int32_t pid);

    // can't be ignored
    bool kill(int32_t pid);
}
