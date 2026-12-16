#include "Readable.hpp"

#include <array>
#include <format>

constexpr std::array SIZE_UNITS = {"B", "KiB", "MiB", "GiB", "TiB"};

std::string          Info::readableSize(uint64_t bytes) {
    if (bytes < 1024)
        return std::format("{} B", bytes);

    double value = bytes;
    size_t unit  = 0;

    // not 1023.95, that'd be "1024.0"
    while (value >= 1023.95 && unit + 1 < SIZE_UNITS.size()) {
        value /= 1024;
        ++unit;
    }

    return std::format("{:.1f} {}", value, SIZE_UNITS[unit]);
}

std::string Info::readablePercent(double fraction) {
    return std::format("{:.1f}%", fraction * 100);
}
