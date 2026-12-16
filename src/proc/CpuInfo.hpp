#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    // what doesn't change
    struct SCpuInfo {
        // e.g. "AMD Ryzen 9 9950X 16-Core Processor", empty if it's not known
        std::string name;

        size_t      cores   = 0;
        size_t      threads = 0;

        // in kHz, 0 if it's not known
        uint64_t maxSpeed = 0;

        // in bytes, of all of them on that level together. L1 is first
        std::vector<uint64_t> caches;
    };

    // the name, cores and threads, from the contents of /proc/cpuinfo
    SCpuInfo parseCpuInfo(std::string_view cpuinfo);

    // e.g. 49152 for "48K", like the caches' sizes in sysfs
    std::optional<uint64_t> parseCacheSize(std::string_view size);

    // seconds since boot, from the contents of /proc/uptime
    std::optional<double> parseUptime(std::string_view uptime);

    SCpuInfo              readCpuInfo();

    // in kHz, of all of the cores on average
    std::optional<uint64_t> readCpuSpeed();
    std::optional<double>   readUptime();
}
