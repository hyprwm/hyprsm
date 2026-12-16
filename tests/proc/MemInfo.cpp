#include "proc/MemInfo.hpp"

#include <gtest/gtest.h>

using namespace Proc;

constexpr std::string_view MEMINFO = "MemTotal:       16303428 kB\n"
                                     "MemFree:         1234567 kB\n"
                                     "MemAvailable:    8151714 kB\n"
                                     "Buffers:          123456 kB\n"
                                     "SwapTotal:       4194300 kB\n"
                                     "SwapFree:        4000000 kB\n"
                                     "HugePages_Total:       0\n"
                                     "Hugepagesize:       2048 kB\n";

TEST(MemInfo, everything) {
    const auto RESULT = parseMemInfo(MEMINFO);
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->total, 16303428ULL * 1024);
    EXPECT_EQ(RESULT->available, 8151714ULL * 1024);
    EXPECT_EQ(RESULT->swapTotal, 4194300ULL * 1024);
    EXPECT_EQ(RESULT->swapFree, 4000000ULL * 1024);
}

TEST(MemInfo, noSwap) {
    const auto RESULT = parseMemInfo("MemTotal: 2048 kB\nMemAvailable: 1024 kB\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->swapTotal, 0);
    EXPECT_EQ(RESULT->swapFree, 0);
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
