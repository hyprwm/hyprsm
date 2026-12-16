#include "proc/Pressure.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Pressure, parse) {
    const auto RESULT = parsePressure("some avg10=2.50 avg60=3.10 avg300=2.91 total=88142610\n"
                                      "full avg10=0.25 avg60=0.00 avg300=0.00 total=0\n");
    ASSERT_TRUE(RESULT);

    EXPECT_DOUBLE_EQ(RESULT->some, 0.025);
    ASSERT_TRUE(RESULT->full);
    EXPECT_DOUBLE_EQ(*RESULT->full, 0.0025);
}

// older kernels have no full line for the cpu
TEST(Pressure, onlySome) {
    const auto RESULT = parsePressure("some avg10=1.00 avg60=0.00 avg300=0.00 total=0\n");
    ASSERT_TRUE(RESULT);

    EXPECT_FALSE(RESULT->full);
}

TEST(Pressure, broken) {
    EXPECT_FALSE(parsePressure(""));
    EXPECT_FALSE(parsePressure("some avg10=x\n"));
}
