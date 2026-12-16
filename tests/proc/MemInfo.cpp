#include "proc/MemInfo.hpp"

#include <gtest/gtest.h>

using namespace Proc;

constexpr std::string_view MEMINFO = "MemTotal:       16303428 kB\n"
                                     "MemFree:         1234567 kB\n"
                                     "MemAvailable:    8151714 kB\n"
                                     "Buffers:          123456 kB\n"
                                     "Cached:          5000000 kB\n"
                                     "Shmem:            800000 kB\n"
                                     "Dirty:              3000 kB\n"
                                     "Writeback:           100 kB\n"
                                     "SReclaimable:    1150000 kB\n"
                                     "SUnreclaim:       600000 kB\n"
                                     "KernelStack:       55000 kB\n"
                                     "PageTables:       200000 kB\n"
                                     "CommitLimit:    12345678 kB\n"
                                     "Committed_AS:   23456789 kB\n"
                                     "SwapTotal:       4194300 kB\n"
                                     "SwapFree:        4000000 kB\n"
                                     "Zswap:             25000 kB\n"
                                     "Zswapped:         100000 kB\n"
                                     "HugePages_Total:       0\n"
                                     "Hugepagesize:       2048 kB\n";

TEST(MemInfo, everything) {
    const auto RESULT = parseMemInfo(MEMINFO);
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->total, 16303428ULL * 1024);
    EXPECT_EQ(RESULT->available, 8151714ULL * 1024);
    EXPECT_EQ(RESULT->swapTotal, 4194300ULL * 1024);
    EXPECT_EQ(RESULT->swapFree, 4000000ULL * 1024);

    EXPECT_EQ(RESULT->free, 1234567ULL * 1024);
    EXPECT_EQ(RESULT->cached, (5000000ULL + 123456) * 1024);
    EXPECT_EQ(RESULT->modified, 3100ULL * 1024);
    EXPECT_EQ(RESULT->shared, 800000ULL * 1024);
    EXPECT_EQ(RESULT->kernelReclaimable, 1150000ULL * 1024);
    EXPECT_EQ(RESULT->kernelUnreclaimable, (600000ULL + 55000 + 200000) * 1024);
    EXPECT_EQ(RESULT->committed, 23456789ULL * 1024);
    EXPECT_EQ(RESULT->commitLimit, 12345678ULL * 1024);
    EXPECT_EQ(RESULT->zswapPool, 25000ULL * 1024);
    EXPECT_EQ(RESULT->zswapStored, 100000ULL * 1024);
}

TEST(MemInfo, noSwap) {
    const auto RESULT = parseMemInfo("MemTotal: 2048 kB\nMemAvailable: 1024 kB\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->swapTotal, 0);
    EXPECT_EQ(RESULT->swapFree, 0);
    EXPECT_EQ(RESULT->zswapStored, 0);
}

TEST(MemInfo, broken) {
    EXPECT_FALSE(parseMemInfo(""));
    EXPECT_FALSE(parseMemInfo("MemTotal: 2048 kB\n"));
    EXPECT_FALSE(parseMemInfo("MemTotal: x kB\nMemAvailable: 1024 kB\n"));
}

// whatever this machine has
TEST(MemInfo, readsTheSystem) {
    const auto RESULT = readMemInfo();
    ASSERT_TRUE(RESULT);

    EXPECT_GT(RESULT->total, 0);
    EXPECT_GE(RESULT->total, RESULT->available);
}
