#include "sampler/SystemReader.hpp"

#include <gtest/gtest.h>

// whatever this machine is doing
TEST(SystemReader, readsTheSystem) {
    CSystemReader reader;

    reader.sample();
    reader.sample();

    const auto  SNAPSHOT = reader.snapshot();
    const auto& LATEST   = SNAPSHOT.sample;
    EXPECT_FALSE(LATEST.processes.empty());
    EXPECT_GE(LATEST.threads, LATEST.processes.size());
    EXPECT_TRUE(LATEST.uptime);
    EXPECT_GT(reader.cpuInfo().threads, 0);
    EXPECT_FALSE(LATEST.cores.empty());
    ASSERT_TRUE(LATEST.memory);

    // the cpu needs two to compare. There's always some memory used
    EXPECT_EQ(SNAPSHOT.cpuHistory.values().size(), 1);
    ASSERT_EQ(SNAPSHOT.memoryHistory.values().size(), 2);
    EXPECT_GT(SNAPSHOT.memoryHistory.values().back(), 0);

    reader.resetHistory();
    EXPECT_TRUE(reader.snapshot().memoryHistory.values().empty());
}
