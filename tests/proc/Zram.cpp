#include "proc/Zram.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Zram, stat) {
    const auto RESULT = parseZramStat("  4194304  1048576  1310720        0  1310720        0        0        0        0\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->original, 4194304);
    EXPECT_EQ(RESULT->compressed, 1048576);
    EXPECT_EQ(RESULT->used, 1310720);
}

TEST(Zram, brokenStat) {
    EXPECT_FALSE(parseZramStat(""));
    EXPECT_FALSE(parseZramStat("4194304 1048576\n"));
    EXPECT_FALSE(parseZramStat("4194304 x 1310720\n"));
}
