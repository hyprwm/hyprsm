#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace Proc {
    // in bytes, of what's in zram, e.g. swap
    struct SZram {
        // before and after it was compressed
        uint64_t original   = 0;
        uint64_t compressed = 0;

        // of the memory, with what it takes to keep track of it
        uint64_t used = 0;
    };

    // from the contents of /sys/block/zram<n>/mm_stat
    std::optional<SZram> parseZramStat(std::string_view mmStat);

    // of all of the devices together, nothing if there's none
    std::optional<SZram> readZram();
}
