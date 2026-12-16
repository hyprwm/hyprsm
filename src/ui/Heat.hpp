#pragma once

#include "ProcessColumns.hpp"

#include <cstdint>
#include <optional>

#include <hyprtoolkit/palette/Color.hpp>

namespace Proc {
    struct SProcessUsage;
}

namespace UI {
    // what processes are compared to, of the whole system
    struct SHeatScale {
        // in bytes
        uint64_t memory = 0;

        // of all disks, in bytes a second, and 0 - 1 of the time the busiest one was busy
        double diskThroughput = 0;
        double diskActive     = 0;
    };

    // 0 - 1 of how much of the system it takes, nothing for columns without heat or what's not known
    std::optional<double> heat(eProcessColumn column, const Proc::SProcessUsage& process, const SHeatScale& scale);

    // like a heat map: yellow, through orange, to red when it's all. Nothing when it's not much
    std::optional<Hyprtoolkit::CHyprColor> heatColor(double heat);
}
