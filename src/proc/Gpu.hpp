#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    struct SGpu {
        // e.g. "card1"
        std::string name;

        // the real path of its device, what its sensor is of
        std::string device;

        // e.g. "AMD", from its PCI vendor
        std::string vendor;

        // 0 - 1
        double busy = 0;

        // in bytes: its own, and what it uses of the system's
        uint64_t vramUsed  = 0;
        uint64_t vramTotal = 0;
        uint64_t gttUsed   = 0;
        uint64_t gttTotal  = 0;

        // in MHz, of the shaders and of the memory
        std::optional<uint64_t> clock;
        std::optional<uint64_t> memoryClock;
    };

    // e.g. 1560 for the "1: 1560Mhz *" line of pp_dpm_sclk, the one in use
    std::optional<uint64_t> parseCurrentClock(std::string_view levels);

    // e.g. "AMD" for "0x1002"
    std::string gpuVendor(std::string_view vendorId);

    // the ones that say how busy they are, e.g. amdgpu's
    std::vector<SGpu> readGpus();
}
