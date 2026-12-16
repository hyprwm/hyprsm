#include "sampler/Sampler.hpp"

#include <gtest/gtest.h>

// whatever this machine is doing
TEST(Sampler, readsTheSystem) {
    CSampler sampler;
    size_t   sampled = 0;

    auto     listener = sampler.m_events.sampled.listen([&sampled] { ++sampled; });

    sampler.sample();
    sampler.sample();

    EXPECT_EQ(sampled, 2);

    const auto& LATEST = sampler.latest();
    EXPECT_FALSE(LATEST.processes.empty());
    EXPECT_GE(LATEST.threads, LATEST.processes.size());
    EXPECT_TRUE(LATEST.uptime);
    EXPECT_GT(sampler.cpuInfo().threads, 0);
    EXPECT_FALSE(LATEST.cores.empty());
    ASSERT_TRUE(LATEST.memory);

    // the cpu needs two to compare. There's always some memory used
    EXPECT_EQ(sampler.cpuHistory().values().size(), 1);
    ASSERT_EQ(sampler.memoryHistory().values().size(), 2);
    EXPECT_GT(sampler.memoryHistory().values().back(), 0);
}
