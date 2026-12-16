#include "proc/Sensors.hpp"

#include <gtest/gtest.h>

using namespace Proc;

static const std::vector<SHwmon> HWMONS = {
    {.name = "nvme", .device = "/sys/devices/pci/nvme/nvme0", .temperatures = {{.label = "Composite", .celsius = 41.9}, {.label = "Sensor 1", .celsius = 50}}},
    {.name = "k10temp", .device = "/sys/devices/pci/0000:00:18.3", .temperatures = {{.label = "Tccd1", .celsius = 60}, {.label = "Tctl", .celsius = 55.5}}},
    {.name = "acpitz", .device = "/sys/devices/virtual/thermal/thermal_zone0", .temperatures = {{.label = "", .celsius = 16.8}}},
};

TEST(Sensors, cpu) {
    EXPECT_EQ(cpuTemperature(HWMONS), 55.5);

    // e.g. in a virtual machine
    EXPECT_EQ(cpuTemperature({HWMONS[2]}), std::nullopt);
}

TEST(Sensors, intel) {
    const std::vector<SHwmon> HWMONS = {{.name = "coretemp", .temperatures = {{.label = "Core 0", .celsius = 40}, {.label = "Package id 0", .celsius = 45}}}};

    EXPECT_EQ(cpuTemperature(HWMONS), 45);
}

TEST(Sensors, hottest) {
    EXPECT_EQ(hottestTemperature(HWMONS), 60);
    EXPECT_EQ(hottestTemperature({}), std::nullopt);
    EXPECT_EQ(hottestTemperature({{.name = "hidpp_battery_0"}}), std::nullopt);
}

TEST(Sensors, device) {
    EXPECT_EQ(deviceTemperature(HWMONS, "/sys/devices/pci/nvme/nvme0"), 41.9);
    EXPECT_EQ(deviceTemperature(HWMONS, "/sys/devices/pci/nvme/nvme1"), std::nullopt);
    EXPECT_EQ(deviceTemperature(HWMONS, ""), std::nullopt);
}

// they're read less often, what's newly read keeps the disks' from before
TEST(Sensors, disksFromBefore) {
    const auto RESULT = withDiskHwmons({HWMONS[1]}, HWMONS);

    ASSERT_EQ(RESULT.size(), 2);
    EXPECT_EQ(RESULT[0].name, "k10temp");
    EXPECT_EQ(RESULT[1].name, "nvme");
    EXPECT_EQ(deviceTemperature(RESULT, "/sys/devices/pci/nvme/nvme0"), 41.9);
}
