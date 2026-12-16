#include "proc/Batteries.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Batteries, laptop) {
    const auto RESULT = parseBattery("BAT0",
                                     "POWER_SUPPLY_NAME=BAT0\n"
                                     "POWER_SUPPLY_TYPE=Battery\n"
                                     "POWER_SUPPLY_STATUS=Discharging\n"
                                     "POWER_SUPPLY_POWER_NOW=10000000\n"
                                     "POWER_SUPPLY_ENERGY_FULL_DESIGN=60000000\n"
                                     "POWER_SUPPLY_ENERGY_FULL=50000000\n"
                                     "POWER_SUPPLY_ENERGY_NOW=25000000\n"
                                     "POWER_SUPPLY_CAPACITY=50\n"
                                     "POWER_SUPPLY_CYCLE_COUNT=123\n"
                                     "POWER_SUPPLY_MODEL_NAME=5B10W13930\n"
                                     "POWER_SUPPLY_MANUFACTURER=SMP\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->model, "SMP 5B10W13930");
    EXPECT_FALSE(RESULT->peripheral);
    EXPECT_EQ(RESULT->status, BATTERY_DISCHARGING);
    EXPECT_EQ(RESULT->charge, 0.5);
    EXPECT_EQ(RESULT->power, 10);
    EXPECT_EQ(RESULT->energy, 25);
    EXPECT_EQ(RESULT->energyFull, 50);
    EXPECT_EQ(RESULT->energyDesign, 60);
    EXPECT_EQ(RESULT->cycles, 123);

    EXPECT_EQ(batteryTimeLeft(*RESULT), 2.5);
}

// in charge, with the voltage to make it energy, and the current to make it power
TEST(Batteries, charge) {
    const auto RESULT = parseBattery("BAT1",
                                     "POWER_SUPPLY_TYPE=Battery\n"
                                     "POWER_SUPPLY_STATUS=Charging\n"
                                     "POWER_SUPPLY_VOLTAGE_NOW=10000000\n"
                                     "POWER_SUPPLY_CURRENT_NOW=500000\n"
                                     "POWER_SUPPLY_CHARGE_FULL=4000000\n"
                                     "POWER_SUPPLY_CHARGE_NOW=3000000\n"
                                     "POWER_SUPPLY_CYCLE_COUNT=0\n");
    ASSERT_TRUE(RESULT);

    // it doesn't count them
    EXPECT_EQ(RESULT->cycles, std::nullopt);

    EXPECT_EQ(RESULT->power, 5);
    EXPECT_EQ(RESULT->energy, 30);
    EXPECT_EQ(RESULT->energyFull, 40);
    EXPECT_EQ(batteryTimeLeft(*RESULT), 2);
}

TEST(Batteries, peripheral) {
    const auto RESULT = parseBattery("hidpp_battery_0",
                                     "POWER_SUPPLY_NAME=hidpp_battery_0\n"
                                     "POWER_SUPPLY_TYPE=Battery\n"
                                     "POWER_SUPPLY_SCOPE=Device\n"
                                     "POWER_SUPPLY_STATUS=Discharging\n"
                                     "POWER_SUPPLY_CAPACITY=94\n"
                                     "POWER_SUPPLY_MODEL_NAME=PRO X2 SUPERSTRIKE\n"
                                     "POWER_SUPPLY_MANUFACTURER=Logitech\n");
    ASSERT_TRUE(RESULT);

    EXPECT_TRUE(RESULT->peripheral);
    EXPECT_EQ(RESULT->charge, 0.94);
    EXPECT_FALSE(RESULT->power);
    EXPECT_FALSE(batteryTimeLeft(*RESULT));
}

TEST(Batteries, notBatteries) {
    EXPECT_FALSE(parseBattery("AC", "POWER_SUPPLY_TYPE=Mains\nPOWER_SUPPLY_ONLINE=1\n"));
    EXPECT_FALSE(parseBattery("x", ""));
}
