#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    //NOLINTNEXTLINE
    enum eBatteryStatus : uint8_t {
        BATTERY_UNKNOWN = 0,
        BATTERY_CHARGING,
        BATTERY_DISCHARGING,
        BATTERY_NOT_CHARGING,
        BATTERY_FULL,
    };

    struct SBattery {
        // e.g. "BAT0"
        std::string name;

        // e.g. "Logitech PRO X2 SUPERSTRIKE", empty if it doesn't say
        std::string model;

        // of a peripheral, like a mouse, not of the system
        bool           peripheral = false;

        eBatteryStatus status = BATTERY_UNKNOWN;

        // 0 - 1
        std::optional<double> charge;

        // in W, what it's charged or drained with
        std::optional<double> power;

        // in Wh: now, when it's full, and when it was new
        std::optional<double> energy;
        std::optional<double> energyFull;
        std::optional<double> energyDesign;

        // how many times it went through all of its charge
        std::optional<uint64_t> cycles;
    };

    // from the contents of its uevent. Nothing if it's not a battery, e.g. a charger
    std::optional<SBattery> parseBattery(std::string_view name, std::string_view uevent);

    // in hours, until it's empty or full. Nothing if it's not known, or it's neither charging nor draining
    std::optional<double> batteryTimeLeft(const SBattery& battery);

    std::vector<SBattery> readBatteries();
}
