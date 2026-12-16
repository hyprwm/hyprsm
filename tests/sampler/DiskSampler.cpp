#include "sampler/DiskSampler.hpp"

#include <gtest/gtest.h>

using namespace Sampling;

TEST(DiskSampler, rates) {
    const Proc::SDiskStat BEFORE = {.readBytes = 1000, .writtenBytes = 0, .reads = 10, .writes = 0, .readTime = 50, .writeTime = 0, .busyTime = 100};
    const Proc::SDiskStat AFTER  = {.readBytes = 5000, .writtenBytes = 2000, .reads = 14, .writes = 4, .readTime = 70, .writeTime = 20, .busyTime = 600};

    const auto            RESULT = diskRates(BEFORE, AFTER, 2);

    EXPECT_DOUBLE_EQ(RESULT.read, 2000);
    EXPECT_DOUBLE_EQ(RESULT.write, 1000);
    EXPECT_DOUBLE_EQ(RESULT.active, 0.25);
    ASSERT_TRUE(RESULT.responseTime);
    EXPECT_DOUBLE_EQ(*RESULT.responseTime, 5);
}

TEST(DiskSampler, idle) {
    const Proc::SDiskStat STAT = {.readBytes = 1000, .reads = 10, .busyTime = 100};

    const auto            RESULT = diskRates(STAT, STAT, 1);

    EXPECT_DOUBLE_EQ(RESULT.read, 0);
    EXPECT_DOUBLE_EQ(RESULT.active, 0);
    EXPECT_FALSE(RESULT.responseTime);
}

// e.g. it was replaced by another one with the same name
TEST(DiskSampler, backwards) {
    const Proc::SDiskStat BEFORE = {.readBytes = 5000, .busyTime = 600};
    const Proc::SDiskStat AFTER  = {.readBytes = 1000, .busyTime = 100};

    const auto            RESULT = diskRates(BEFORE, AFTER, 1);

    EXPECT_DOUBLE_EQ(RESULT.read, 0);
    EXPECT_DOUBLE_EQ(RESULT.active, 0);
}
