#include "Heat.hpp"

#include "../helpers/Memory.hpp"
#include "../proc/ProcessList.hpp"

#include <algorithm>
#include <array>

using namespace Hyprtoolkit;

// below it, there's nothing to point out
constexpr double HEAT_FROM = 0.1;

// from HEAT_FROM to all of it, evenly apart
constexpr std::array<std::array<double, 3>, 3> STOPS = {{
    {1.0, 0.8, 0.2},
    {1.0, 0.5, 0.1},
    {0.9, 0.15, 0.1},
}};

// a tint, so it works on light and dark themes alike. Stronger the hotter it is
constexpr double      ALPHA_FROM = 0.25;
constexpr double      ALPHA_TO   = 0.5;

std::optional<double> UI::heat(eProcessColumn column, const Proc::SProcessUsage& process, const SHeatScale& scale) {
    switch (column) {
        case PROCESS_COLUMN_CPU: return process.cpu;
        case PROCESS_COLUMN_GPU: return process.gpu;

        case PROCESS_COLUMN_MEMORY: {
            if (scale.memory == 0)
                return std::nullopt;

            return sc<double>(process.memory) / sc<double>(scale.memory);
        }

        // its share of what the disks did, of how busy they were
        case PROCESS_COLUMN_DISK: {
            if (!process.disk || scale.diskThroughput <= 0)
                return std::nullopt;

            return std::min(*process.disk / scale.diskThroughput, 1.0) * scale.diskActive;
        }

        default: return std::nullopt;
    }
}

std::optional<CHyprColor> UI::heatColor(double heat) {
    if (heat < HEAT_FROM)
        return std::nullopt;

    const auto AT    = (std::min(heat, 1.0) - HEAT_FROM) / (1.0 - HEAT_FROM);
    const auto SPAN  = AT * sc<double>(STOPS.size() - 1);
    const auto INDEX = std::min(sc<size_t>(SPAN), STOPS.size() - 2);
    const auto PART  = SPAN - sc<double>(INDEX);

    const auto MIX = [&](size_t channel) { return sc<float>(STOPS[INDEX][channel] + ((STOPS[INDEX + 1][channel] - STOPS[INDEX][channel]) * PART)); };

    return CHyprColor{MIX(0), MIX(1), MIX(2), sc<float>(ALPHA_FROM + ((ALPHA_TO - ALPHA_FROM) * AT))};
}
