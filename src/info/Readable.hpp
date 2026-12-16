#pragma once

#include <cstdint>
#include <string>

namespace Info {
    // e.g. "3.4 GiB"
    std::string readableSize(uint64_t bytes);

    // e.g. "12.4 MiB/s"
    std::string readableByteRate(double bytesPerSecond);

    // e.g. "94.3 Mbps", from bytes. Networks are measured in bits
    std::string readableBitRate(double bytesPerSecond);

    // e.g. "12.5%", from 0 - 1
    std::string readablePercent(double fraction);

    // e.g. "54 °C"
    std::string readableTemperature(double celsius);

    // e.g. "45.2 W"
    std::string readablePower(double watts);

    // e.g. "4.39 GHz", from kHz
    std::string readableSpeed(uint64_t kHz);

    // e.g. "3:04:05:06" for 3 days, 4 hours, 5 minutes and 6 seconds
    std::string readableDuration(double seconds);
}
