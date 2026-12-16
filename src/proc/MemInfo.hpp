#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace Proc {
    // in bytes
    struct SMemInfo {
        uint64_t total     = 0;
        uint64_t available = 0;
        uint64_t swapTotal = 0;
        uint64_t swapFree  = 0;
    };

    // from the contents of /proc/meminfo
    std::optional<SMemInfo> parseMemInfo(std::string_view meminfo);
    std::optional<SMemInfo> readMemInfo();
}
