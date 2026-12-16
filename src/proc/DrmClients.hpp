#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace Proc {
    // what a process does with a gpu through one of its fds
    struct SDrmClient {
        // the same for fds that are copies of one another
        uint64_t id = 0;

        // ns each engine was busy for, e.g. "gfx", since it started
        std::unordered_map<std::string, uint64_t> engines;

        // of the gpu's own memory, in bytes
        uint64_t vram = 0;
    };

    // from the contents of /proc/<pid>/fdinfo/<fd>. Nothing if it's not a gpu's
    std::optional<SDrmClient> parseDrmFdinfo(std::string_view fdinfo);

    // e.g. the fds of /dev/dri/renderD128, only ours can be looked into
    std::vector<std::string> drmFds(int32_t pid);

    // the ones of a process' fds, each once
    std::vector<SDrmClient> readDrmClients(int32_t pid, const std::vector<std::string>& fds);

    // 0 - 1, of the busiest engine, elapsed is in seconds
    double drmBusy(const std::unordered_map<std::string, uint64_t>& before, const std::unordered_map<std::string, uint64_t>& after, double elapsed);
}
