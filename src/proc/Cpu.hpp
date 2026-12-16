#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace Proc {
    // in jiffies, since boot
    struct SCpuTimes {
        uint64_t busy  = 0;
        uint64_t total = 0;
    };

    struct SCpuStat {
        // of all of the cores together
        SCpuTimes              all;
        std::vector<SCpuTimes> cores;
    };

    // from the contents of /proc/stat
    std::optional<SCpuStat> parseCpuStat(std::string_view stat);
    std::optional<SCpuStat> readCpuStat();

    // 0 - 1, how busy it was between the two
    double cpuUsage(const SCpuTimes& before, const SCpuTimes& after);
}
