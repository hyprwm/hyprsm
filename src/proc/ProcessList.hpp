#pragma once

#include "Process.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace Proc {
    struct SProcessUsage {
        int32_t     pid    = 0;
        int32_t     parent = 0;
        std::string name;
        uint32_t    uid = 0;

        // with spaces between the arguments, empty for kernel threads. It's filled in apart from the rest
        std::string commandLine;

        // 0 - 1, of all of the cores together
        double   cpu = 0;

        uint64_t memory = 0;
        uint64_t swap   = 0;
        bool     kernel = false;

        uint32_t threads = 0;
        int32_t  nice    = 0;

        // in jiffies, since boot
        uint64_t startTime = 0;

        // read and written, in bytes a second. Only ours can be looked into
        std::optional<double> disk;

        // 0 - 1, and of its memory in bytes. Only ours, and only the ones using one
        std::optional<double>   gpu;
        std::optional<uint64_t> gpuMemory;

        // e.g. 'T' when it's stopped
        char state = '?';

        // the systemd service it's in, e.g. "pipewire.service". Empty if it's not in one
        std::string service;
    };
}

// how busy processes were since the last update
class CProcessList {
  public:
    // the processes, and the time all of the cores spent, from about the same moment. Elapsed is seconds since the last one, for rates
    std::vector<Proc::SProcessUsage> update(std::vector<Proc::SProcess> processes, uint64_t cpuTotal, std::optional<double> elapsed = std::nullopt);

  private:
    // of the last update, by pid
    std::unordered_map<int32_t, uint64_t> m_cpuTimes;
    uint64_t                              m_cpuTotal = 0;
    std::unordered_map<int32_t, uint64_t> m_diskIo;
};
