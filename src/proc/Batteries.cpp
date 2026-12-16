#include "Batteries.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <unordered_map>

constexpr std::string_view POWER_SUPPLY = "/sys/class/power_supply";
constexpr std::string_view PREFIX       = "POWER_SUPPLY_";

// the kernel's are in µW, µWh, µA, µAh and µV
constexpr double            MICRO = 1'000'000;

static Proc::eBatteryStatus status(std::string_view text) {
    if (text == "Charging")
        return Proc::BATTERY_CHARGING;
    if (text == "Discharging")
        return Proc::BATTERY_DISCHARGING;
    if (text == "Not charging")
        return Proc::BATTERY_NOT_CHARGING;
    if (text == "Full")
        return Proc::BATTERY_FULL;

    return Proc::BATTERY_UNKNOWN;
}

std::optional<Proc::SBattery> Proc::parseBattery(std::string_view name, std::string_view uevent) {
    std::unordered_map<std::string_view, std::string_view> fields;

    // e.g. "POWER_SUPPLY_CAPACITY=94"
    for (const auto& line : lines(uevent)) {
        const auto EQUALS = line.find('=');
        if (!line.starts_with(PREFIX) || EQUALS == std::string_view::npos)
            continue;

        fields[line.substr(PREFIX.size(), EQUALS - PREFIX.size())] = line.substr(EQUALS + 1);
    }

    if (fields["TYPE"] != "Battery")
        return std::nullopt;

    const auto micro = [&fields](std::string_view key) -> std::optional<double> {
        const auto VALUE = signedNumber(fields[key]);
        return VALUE ? std::optional{sc<double>(*VALUE) / MICRO} : std::nullopt;
    };

    // some say how much energy they have, some how much charge, which takes the voltage to be energy
    const auto VOLTAGE = micro("VOLTAGE_NOW");
    const auto energy  = [&micro, &VOLTAGE](std::string_view energyKey, std::string_view chargeKey) -> std::optional<double> {
        if (const auto ENERGY = micro(energyKey); ENERGY)
            return ENERGY;

        const auto CHARGE = micro(chargeKey);
        return CHARGE && VOLTAGE ? std::optional{*CHARGE * *VOLTAGE} : std::nullopt;
    };

    const auto CURRENT  = micro("CURRENT_NOW");
    auto       power    = micro("POWER_NOW");
    const auto CAPACITY = number(fields["CAPACITY"]);

    if (!power && CURRENT && VOLTAGE)
        power = *CURRENT * *VOLTAGE;

    const auto MANUFACTURER = fields["MANUFACTURER"];
    const auto MODEL        = fields["MODEL_NAME"];

    // a lot of them say 0 when they don't count
    const auto CYCLES = number(fields["CYCLE_COUNT"]);

    return SBattery{
        .name         = std::string{name},
        .model        = MANUFACTURER.empty() ? std::string{MODEL} : std::string{MANUFACTURER} + " " + std::string{MODEL},
        .peripheral   = fields["SCOPE"] == "Device",
        .status       = status(fields["STATUS"]),
        .charge       = CAPACITY ? std::optional{std::clamp(sc<double>(*CAPACITY) / 100, 0.0, 1.0)} : std::nullopt,
        .power        = power ? std::optional{std::abs(*power)} : std::nullopt,
        .energy       = energy("ENERGY_NOW", "CHARGE_NOW"),
        .energyFull   = energy("ENERGY_FULL", "CHARGE_FULL"),
        .energyDesign = energy("ENERGY_FULL_DESIGN", "CHARGE_FULL_DESIGN"),
        .cycles       = CYCLES && *CYCLES > 0 ? CYCLES : std::nullopt,
    };
}

std::optional<double> Proc::batteryTimeLeft(const SBattery& battery) {
    if (!battery.power || *battery.power <= 0 || !battery.energy)
        return std::nullopt;

    if (battery.status == BATTERY_DISCHARGING)
        return *battery.energy / *battery.power;

    if (battery.status == BATTERY_CHARGING && battery.energyFull)
        return std::max(0.0, *battery.energyFull - *battery.energy) / *battery.power;

    return std::nullopt;
}

std::vector<Proc::SBattery> Proc::readBatteries() {
    std::vector<SBattery> result;
    std::error_code       ec;

    for (const auto& entry : std::filesystem::directory_iterator(POWER_SUPPLY, ec)) {
        const auto NAME = entry.path().filename().string();

        if (auto battery = parseBattery(NAME, readFile(entry.path() / "uevent").value_or("")); battery)
            result.emplace_back(std::move(*battery));
    }

    // the system's first
    std::ranges::sort(result, [](const auto& a, const auto& b) { return a.peripheral != b.peripheral ? !a.peripheral : a.name < b.name; });
    return result;
}
