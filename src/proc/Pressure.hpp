#pragma once

#include <optional>
#include <string_view>

namespace Proc {
    // of the last 10 seconds, 0 - 1 of the time something waited for it
    struct SPressure {
        // at least one task
        double some = 0;

        // every one, there's no such thing for the cpu as a whole
        std::optional<double> full;
    };

    // from the contents of e.g. /proc/pressure/memory
    std::optional<SPressure> parsePressure(std::string_view pressure);

    // e.g. "cpu", "memory" or "io". Nothing if the kernel doesn't track it
    std::optional<SPressure> readPressure(std::string_view resource);
}
