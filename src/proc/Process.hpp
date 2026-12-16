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

        // 0 for the ones the kernel started
        int32_t parent = 0;

        // user and system, in jiffies
        uint64_t cpuTime = 0;

        uint32_t threads = 0;

        // -20 - 19, the higher the less it's picked
        int32_t nice = 0;

        // in jiffies, since boot
        uint64_t startTime = 0;

        // the kernel's own work, e.g. kworker
        bool kernel = false;

        // e.g. 'S' sleeping, or 'T' stopped
        char state = '?';
    };

    // from /proc/<pid>/status
    struct SProcessStatus {
        // effective
        uint32_t uid = 0;

        // resident, and swapped out, in bytes. Kernel threads have none
        uint64_t memory = 0;
        uint64_t swap   = 0;
    };

    struct SProcess {
        int32_t     pid    = 0;
        int32_t     parent = 0;
        std::string name;
        uint32_t    uid       = 0;
        uint64_t    cpuTime   = 0;
        uint64_t    memory    = 0;
        uint64_t    swap      = 0;
        uint32_t    threads   = 0;
        int32_t     nice      = 0;
        uint64_t    startTime = 0;
        bool        kernel    = false;

        // read and written of the storage, in bytes. Only ours can be looked into
        std::optional<uint64_t> diskIo;
        char                    state = '?';

        // the systemd service it's in, e.g. "pipewire.service". Empty if it's not in one
        std::string service;
    };

    // the whole name of one the kernel cut, or of one of nix's wrappers, from argv[0]: e.g. "dbus-broker-launch" for "dbus-broker-lau", "Hyprland" for ".Hyprland-wrapp"
    std::string                   processName(std::string_view comm, std::string_view cmdline);

    std::optional<SProcessStat>   parseProcessStat(std::string_view stat);
    std::optional<SProcessStatus> parseProcessStatus(std::string_view status);

    // without threads. The ones that are gone before they're read are left out
    std::vector<SProcess> readProcesses();
}
