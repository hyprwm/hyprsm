#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    // since boot
    struct SDiskStat {
        std::string name;
        uint64_t    readBytes    = 0;
        uint64_t    writtenBytes = 0;

        // what was done, and how long it took, in ms
        uint64_t reads     = 0;
        uint64_t writes    = 0;
        uint64_t readTime  = 0;
        uint64_t writeTime = 0;

        // how long it was doing anything at all, in ms
        uint64_t busyTime = 0;
    };

    // a filesystem on it
    struct SVolume {
        std::string mountPoint;
        std::string type;

        // in bytes
        uint64_t total = 0;
        uint64_t free  = 0;
    };

    // what doesn't change, besides the volumes
    struct SDiskInfo {
        std::string name;
        std::string model;
        uint64_t    size       = 0;
        bool        rotational = false;

        // the real path of its device, what its sensor is of
        std::string          device;
        std::vector<SVolume> volumes;
    };

    // a mount, from /proc/self/mountinfo
    struct SMount {
        // e.g. "259:2"
        std::string device;
        std::string mountPoint;
        std::string type;
    };

    // every one in the contents of /proc/diskstats, partitions too
    std::vector<SDiskStat> parseDiskStats(std::string_view diskstats);

    // mount points with "\040" for a space and the like, as they are
    std::vector<SMount> parseMountInfo(std::string_view mountinfo);

    // the real ones: not partitions, loops, or empty drives
    std::vector<std::string> physicalDisks();

    std::vector<SDiskStat>   readDiskStats();

    // with what's mounted from it, and how full that is
    std::optional<SDiskInfo> readDiskInfo(const std::string& name);
}
