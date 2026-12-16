#include "Sensors.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <format>
#include <iterator>
#include <utility>

#include <hyprutils/string/String.hpp>

constexpr std::string_view HWMON = "/sys/class/hwmon";

// there's no more than a handful of each
constexpr size_t MAX_SENSORS = 16;

// of nvme and sata disks
constexpr std::array<std::string_view, 2> DISK_HWMONS = {"nvme", "drivetemp"};

// the cpu's drivers, and their sensor that's of the whole cpu
constexpr auto     CPU_SENSORS = std::to_array<std::pair<std::string_view, std::string_view>>({
    {"k10temp", "Tctl"},
    {"k10temp", "Tdie"},
    {"zenpower", "Tdie"},
    {"coretemp", "Package id 0"},
});

static std::string trimmedFile(const std::filesystem::path& path) {
    return std::string{Hyprutils::String::trim(Proc::readFile(path).value_or(""))};
}

bool Proc::isDiskHwmon(const SHwmon& hwmon) {
    return std::ranges::contains(DISK_HWMONS, hwmon.name);
}

std::vector<Proc::SHwmon> Proc::readHwmons(bool withDisks) {
    std::vector<SHwmon> result;
    std::error_code     ec;

    for (const auto& entry : std::filesystem::directory_iterator(HWMON, ec)) {
        const auto& PATH  = entry.path();
        SHwmon      hwmon = {.name = trimmedFile(PATH / "name")};

        if (!withDisks && isDiskHwmon(hwmon))
            continue;

        hwmon.device = std::filesystem::canonical(PATH / "device", ec).string();

        // e.g. temp1_input, in millidegrees. They can start at 1 or 0, and skip some
        for (size_t i = 0; i <= MAX_SENSORS; ++i) {
            if (const auto TEMPERATURE = signedNumber(trimmedFile(PATH / std::format("temp{}_input", i))); TEMPERATURE)
                hwmon.temperatures.emplace_back(STemperature{.label = trimmedFile(PATH / std::format("temp{}_label", i)), .celsius = sc<double>(*TEMPERATURE) / 1000});

            if (const auto FAN = number(trimmedFile(PATH / std::format("fan{}_input", i))); FAN)
                hwmon.fans.emplace_back(SFan{.label = trimmedFile(PATH / std::format("fan{}_label", i)), .rpm = *FAN});
        }

        // in µW, newer kernels have it as power1_input
        const auto POWER = number(trimmedFile(PATH / "power1_average")).or_else([&PATH] { return number(trimmedFile(PATH / "power1_input")); });
        if (POWER)
            hwmon.power = sc<double>(*POWER) / 1'000'000;

        result.emplace_back(std::move(hwmon));
    }

    return result;
}

std::vector<Proc::SHwmon> Proc::withDiskHwmons(std::vector<SHwmon> read, const std::vector<SHwmon>& before) {
    std::ranges::copy_if(before, std::back_inserter(read), isDiskHwmon);
    return read;
}

std::optional<double> Proc::cpuTemperature(const std::vector<SHwmon>& hwmons) {
    for (const auto& [driver, label] : CPU_SENSORS) {
        for (const auto& hwmon : hwmons) {
            if (hwmon.name != driver)
                continue;

            const auto IT = std::ranges::find(hwmon.temperatures, label, &STemperature::label);
            if (IT != hwmon.temperatures.end())
                return IT->celsius;
        }
    }

    return std::nullopt;
}

std::optional<double> Proc::hottestTemperature(const std::vector<SHwmon>& hwmons) {
    std::optional<double> result;

    for (const auto& hwmon : hwmons) {
        for (const auto& temperature : hwmon.temperatures) {
            result = std::max(result.value_or(temperature.celsius), temperature.celsius);
        }
    }

    return result;
}

std::optional<double> Proc::deviceTemperature(const std::vector<SHwmon>& hwmons, const std::string& device) {
    const auto HWMON = deviceHwmon(hwmons, device);
    if (!HWMON || HWMON->temperatures.empty())
        return std::nullopt;

    return HWMON->temperatures.front().celsius;
}

std::optional<Proc::SHwmon> Proc::deviceHwmon(const std::vector<SHwmon>& hwmons, const std::string& device) {
    if (device.empty())
        return std::nullopt;

    const auto IT = std::ranges::find(hwmons, device, &SHwmon::device);
    return IT == hwmons.end() ? std::nullopt : std::optional{*IT};
}
