#include "proc/Cpu.hpp"

#include <gtest/gtest.h>

using namespace Proc;

constexpr std::string_view STAT = "cpu  100 20 30 400 50 6 7 8 9 10\n"
                                  "cpu0 60 10 20 200 25 3 4 5 9 10\n"
                                  "cpu1 40 10 10 200 25 3 3 3 0 0\n"
                                  "intr 199292311 9 0 0 0\n"
                                  "ctxt 418437581\n"
                                  "btime 1765890000\n";

TEST(Cpu, stat) {
    const auto RESULT = parseCpuStat(STAT);
    ASSERT_TRUE(RESULT);

    // without the guest times, idle and iowait aren't busy
    EXPECT_EQ(RESULT->all.total, 621);
    EXPECT_EQ(RESULT->all.busy, 171);

    ASSERT_EQ(RESULT->cores.size(), 2);
    EXPECT_EQ(RESULT->cores[0].total, 327);
    EXPECT_EQ(RESULT->cores[0].busy, 102);
    EXPECT_EQ(RESULT->cores[1].total, 294);
    EXPECT_EQ(RESULT->cores[1].busy, 69);
}

TEST(Cpu, oldKernels) {
    const auto RESULT = parseCpuStat("cpu 1 2 3 4\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->all.total, 10);
    EXPECT_EQ(RESULT->all.busy, 6);
}

TEST(Cpu, broken) {
    EXPECT_FALSE(parseCpuStat(""));
    EXPECT_FALSE(parseCpuStat("intr 1 2 3\n"));
    EXPECT_FALSE(parseCpuStat("cpu 1 2 3\n"));
    EXPECT_FALSE(parseCpuStat("cpu 1 2 x 4\n"));
}

TEST(Cpu, usage) {
    EXPECT_DOUBLE_EQ(cpuUsage({.busy = 100, .total = 1000}, {.busy = 150, .total = 1100}), 0.5);
    EXPECT_DOUBLE_EQ(cpuUsage({.busy = 100, .total = 1000}, {.busy = 200, .total = 1100}), 1);

    // no time passed, or it went backwards
    EXPECT_DOUBLE_EQ(cpuUsage({.busy = 100, .total = 1000}, {.busy = 100, .total = 1000}), 0);
    EXPECT_DOUBLE_EQ(cpuUsage({.busy = 100, .total = 1000}, {.busy = 90, .total = 1100}), 0);
}

// whatever this machine has
TEST(Cpu, readsTheSystem) {
    const auto RESULT = readCpuStat();
    ASSERT_TRUE(RESULT);

    EXPECT_FALSE(RESULT->cores.empty());
    EXPECT_GE(RESULT->all.total, RESULT->all.busy);
}
