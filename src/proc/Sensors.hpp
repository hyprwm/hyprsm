#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace Proc {
    struct STemperature {
        // e.g. "Tctl", empty if it has none
        std::string label;
        double      celsius = 0;
    };

    struct SFan {
        // e.g. "CPU Fan", empty if it has none
        std::string label;
        uint64_t    rpm = 0;
    };

    // a hardware monitor, e.g. the cpu's or a disk's
    struct SHwmon {
        // of its driver, e.g. "k10temp"
        std::string name;

        // the real path of what it's of, to tell e.g. which disk it is
        std::string               device;

        std::vector<STemperature> temperatures;

        std::vector<SFan>         fans;

        // in W
        std::optional<double> power;
    };

    // reading a disk's asks the disk itself, which is slow
    bool isDiskHwmon(const SHwmon& hwmon);

    // the disks' only with withDisks
    std::vector<SHwmon> readHwmons(bool withDisks = true);

    // what was read without the disks', with the disks' from before
    std::vector<SHwmon> withDiskHwmons(std::vector<SHwmon> read, const std::vector<SHwmon>& before);

    // from its driver, e.g. k10temp's "Tctl"
    std::optional<double> cpuTemperature(const std::vector<SHwmon>& hwmons);

    // of every sensor, nothing if there's none
    std::optional<double> hottestTemperature(const std::vector<SHwmon>& hwmons);

    // the first one of whatever monitors that device, by its real path
    std::optional<double> deviceTemperature(const std::vector<SHwmon>& hwmons, const std::string& device);

    // the one of that device, e.g. a gpu's
    std::optional<SHwmon> deviceHwmon(const std::vector<SHwmon>& hwmons, const std::string& device);
}
