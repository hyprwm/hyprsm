#include "proc/Gpu.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Gpu, clock) {
    EXPECT_EQ(parseCurrentClock("0: 500Mhz \n1: 1560Mhz *\n2: 2520Mhz \n"), 1560);

    // none in use, or nothing at all
    EXPECT_EQ(parseCurrentClock("0: 500Mhz \n1: 1560Mhz \n"), std::nullopt);
    EXPECT_EQ(parseCurrentClock(""), std::nullopt);
}

TEST(Gpu, vendor) {
    EXPECT_EQ(gpuVendor("0x1002"), "AMD");
    EXPECT_EQ(gpuVendor("0x8086"), "Intel");
    EXPECT_EQ(gpuVendor("0x1234"), "0x1234");
}
