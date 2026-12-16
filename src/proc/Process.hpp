#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    // from /proc/<pid>/stat
    struct SProcessStat {
        // cut to 15 characters by the kernel
        std::string name;

        // user and system, in jiffies
        uint64_t cpuTime = 0;
    };

    // from /proc/<pid>/status
    struct SProcessStatus {
        // effective
        uint32_t uid = 0;

        // resident, in bytes. Kernel threads have none
        uint64_t memory = 0;
    };

    struct SProcess {
        int32_t     pid = 0;
        std::string name;
        uint32_t    uid     = 0;
        uint64_t    cpuTime = 0;
        uint64_t    memory  = 0;
    };

    std::optional<SProcessStat>   parseProcessStat(std::string_view stat);
    std::optional<SProcessStatus> parseProcessStatus(std::string_view status);

    // without threads. The ones that are gone before they're read are left out
    std::vector<SProcess> readProcesses();
}
