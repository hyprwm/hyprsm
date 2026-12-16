#include "ui/SensorsView.hpp"
#include "i18n/Engine.hpp"
#include "proc/Sensors.hpp"
#include "sampler/History.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(SensorsView, groups) {
    I18n::initEngine();

    const std::vector<Proc::SHwmon> HWMONS = {
        {.name = "nvme", .device = "/sys/devices/pci/nvme/nvme0", .temperatures = {{.label = "Composite", .celsius = 41.9}}},
        {.name = "nct6799", .device = "/sys/devices/platform/nct6775.656", .temperatures = {{.label = "", .celsius = 30}}, .fans = {{.label = "", .rpm = 1200}}, .power = 2.5},
        {.name = "hidpp_battery_0"},
    };

    const auto RESULT = sensorGroups(HWMONS, {{"/sys/devices/pci/nvme/nvme0", "Disk nvme0n1"}});

    // the battery reads nothing, the rest are by title
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].title, "Disk nvme0n1");
    EXPECT_EQ(RESULT[0].labels, (std::vector<std::string>{"Composite"}));

    // the driver's name when it's of nothing known, and places for what has no label
    EXPECT_EQ(RESULT[1].title, "nct6799");
    ASSERT_EQ(RESULT[1].labels.size(), 3);
    EXPECT_EQ(RESULT[1].labels[0], I18n::localize(I18n::TXT_KEY_SENSOR_TEMPERATURE, {{"index", "1"}}));
    EXPECT_EQ(RESULT[1].labels[1], I18n::localize(I18n::TXT_KEY_SENSOR_FAN, {{"index", "1"}}));
    EXPECT_EQ(RESULT[1].labels[2], I18n::localize(I18n::TXT_KEY_STAT_POWER));
    EXPECT_EQ(RESULT[1].values.size(), 3);
}

TEST(SensorsView, maximum) {
    CHistory history{4};
    EXPECT_EQ(temperatureMaximum(history), 100);

    history.push(60);
    EXPECT_EQ(temperatureMaximum(history), 100);

    history.push(105);
    EXPECT_EQ(temperatureMaximum(history), 105);
}
