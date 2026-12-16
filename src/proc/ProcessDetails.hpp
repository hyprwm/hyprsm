#pragma once

#include "Cgroup.hpp"
#include "Connections.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    // from /proc/<pid>/stat
    struct SProcessScheduling {
        // e.g. 'R' running, 'S' sleeping
        char     state    = '?';
        int32_t  parent   = 0;
        int64_t  priority = 0;
        int64_t  nice     = 0;
        uint32_t threads  = 0;

        // SCHED_OTHER, SCHED_FIFO...
        uint32_t policy = 0;

        // in jiffies: user and system, and since boot
        uint64_t cpuTime   = 0;
        uint64_t startTime = 0;
    };

    // from /proc/<pid>/status, in bytes
    struct SProcessMemory {
        uint64_t residentAnonymous = 0;
        uint64_t residentFile      = 0;
        uint64_t residentShared    = 0;
        uint64_t swap              = 0;
        uint64_t virtualSize       = 0;
        uint64_t peakResident      = 0;

        // how often it gave the cpu up, and how often it was taken
        uint64_t voluntarySwitches   = 0;
        uint64_t involuntarySwitches = 0;
    };

    // from /proc/<pid>/io, of the storage
    struct SProcessIo {
        uint64_t read    = 0;
        uint64_t written = 0;
    };

    // all that's known about one. What's only readable for our own processes is empty otherwise
    struct SProcessDetails {
        SProcessScheduling        scheduling;
        SProcessMemory            memory;
        std::optional<SProcessIo> io;
        std::optional<size_t>     openFiles;
        std::optional<int64_t>    oomScore;
        std::string               commandLine;
        std::string               executable;
        std::string               workingDirectory;

        // the systemd one, e.g. "pipewire.service", empty if it's in none
        std::string               unit;
        std::optional<SContainer> container;

        // tcp and udp, of the ones that can be looked into
        std::optional<std::vector<SConnection>> connections;
    };

    std::optional<SProcessScheduling> parseScheduling(std::string_view stat);
    SProcessMemory                    parseProcessMemory(std::string_view status);
    std::optional<SProcessIo>         parseProcessIo(std::string_view io);

    // the arguments are split by NULs, they're spaces instead
    std::string parseCommandLine(std::string_view cmdline);

    // e.g. 2.5 for 250 jiffies
    double jiffiesToSeconds(uint64_t jiffies);

    // nothing if it's gone
    std::optional<SProcessDetails> readProcessDetails(int32_t pid);
}
