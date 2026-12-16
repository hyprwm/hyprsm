#include "proc/ProcessList.hpp"

#include <gtest/gtest.h>

using namespace Proc;

static SProcess process(int32_t pid, uint64_t cpuTime) {
    return SProcess{.pid = pid, .parent = 1, .name = "a", .uid = 1000, .cpuTime = cpuTime, .memory = 4096};
}

TEST(ProcessList, nothingAtFirst) {
    CProcessList list;

    const auto   RESULT = list.update({process(1, 500)}, 10'000);
    ASSERT_EQ(RESULT.size(), 1);

    EXPECT_EQ(RESULT[0].pid, 1);
    EXPECT_EQ(RESULT[0].parent, 1);
    EXPECT_EQ(RESULT[0].name, "a");
    EXPECT_EQ(RESULT[0].uid, 1000);
    EXPECT_EQ(RESULT[0].memory, 4096);
    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 0);
}

TEST(ProcessList, sinceTheLastUpdate) {
    CProcessList list;
    list.update({process(1, 500), process(2, 100)}, 10'000);

    const auto RESULT = list.update({process(1, 550), process(2, 100)}, 10'200);
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 0.25);
    EXPECT_DOUBLE_EQ(RESULT[1].cpu, 0);
}

TEST(ProcessList, newAndGone) {
    CProcessList list;
    list.update({process(1, 500)}, 10'000);
    list.update({process(2, 100)}, 10'200);

    // 1 was forgotten when it was gone, so it's new again
    const auto RESULT = list.update({process(1, 600), process(2, 150)}, 10'400);
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 0);
    EXPECT_DOUBLE_EQ(RESULT[1].cpu, 0.25);
}

TEST(ProcessList, reusedPid) {
    CProcessList list;
    list.update({process(1, 500)}, 10'000);

    const auto RESULT = list.update({process(1, 20)}, 10'200);
    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 0);
}

TEST(ProcessList, noTimePassed) {
    CProcessList list;
    list.update({process(1, 500)}, 10'000);

    const auto RESULT = list.update({process(1, 550)}, 10'000);
    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 0);
}

// jiffies of processes and of the cores aren't read at the exact same moment
TEST(ProcessList, clamped) {
    CProcessList list;
    list.update({process(1, 500)}, 10'000);

    const auto RESULT = list.update({process(1, 800)}, 10'200);
    EXPECT_DOUBLE_EQ(RESULT[0].cpu, 1);
}

TEST(ProcessList, disk) {
    CProcessList list;

    auto         first = process(1, 500);
    first.diskIo       = 1000;
    list.update({first}, 10'000, std::nullopt);

    auto second   = process(1, 500);
    second.diskIo = 5000;

    // others' can't be read
    const auto RESULT = list.update({second, process(2, 100)}, 10'100, 2);
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].disk, 2000);
    EXPECT_EQ(RESULT[1].disk, std::nullopt);
}
