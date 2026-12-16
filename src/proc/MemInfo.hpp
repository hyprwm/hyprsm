#pragma once

#include <cstdint>
#include <optional>
#include <string_view>

namespace Proc {
    // in bytes. What isn't there on a kernel is 0
    struct SMemInfo {
        uint64_t total     = 0;
        uint64_t available = 0;
        uint64_t free      = 0;

        // of files, which can be dropped. Modified is the part of it that has to be written first
        uint64_t cached   = 0;
        uint64_t modified = 0;

        // in tmpfs and shared memory
        uint64_t shared = 0;

        // what the kernel took for itself: slabs it can drop, and ones it can't, its stacks and page tables
        uint64_t kernelReclaimable   = 0;
        uint64_t kernelUnreclaimable = 0;

        // what's been promised to processes, and how much can be before it says no
        uint64_t committed   = 0;
        uint64_t commitLimit = 0;

        uint64_t swapTotal = 0;
        uint64_t swapFree  = 0;

        // what zswap holds, compressed into its pool, before it's swapped
        uint64_t zswapPool   = 0;
        uint64_t zswapStored = 0;
    };

    // from the contents of /proc/meminfo
    std::optional<SMemInfo> parseMemInfo(std::string_view meminfo);
    std::optional<SMemInfo> readMemInfo();
}
