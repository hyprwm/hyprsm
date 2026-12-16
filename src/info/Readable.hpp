#pragma once

#include <cstdint>
#include <string>

namespace Info {
    // e.g. "3.4 GiB"
    std::string readableSize(uint64_t bytes);

    // e.g. "12.5%", from 0 - 1
    std::string readablePercent(double fraction);
}
