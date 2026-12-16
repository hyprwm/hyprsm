#include "ui/ProcessSort.hpp"
#include "apps/Groups.hpp"
#include "proc/ProcessList.hpp"
#include "proc/Users.hpp"

#include <gtest/gtest.h>

#include <algorithm>

using namespace UI;

// uids nobody has, so the users are their numbers
static const std::vector<Proc::SProcessUsage> PROCESSES = {
    {.pid = 30, .name = "beta", .uid = 4'000'000'002, .cpu = 0.1, .memory = 300, .swap = 10, .threads = 2, .nice = 0, .startTime = 300},
    {.pid = 10, .name = "Alpha", .uid = 4'000'000'001, .cpu = 0.5, .memory = 100, .swap = 30, .threads = 8, .nice = 5, .startTime = 100},
    {.pid = 20, .name = "gamma", .uid = 4'000'000'001, .cpu = 0.1, .memory = 200, .swap = 20, .threads = 1, .nice = -5, .startTime = 200},
};

static std::vector<int32_t> sorted(const SProcessSort& sort) {
    CUsers users;
    auto   processes = PROCESSES;
    sortProcesses(processes, sort, users);

    std::vector<int32_t> pids;
    std::ranges::transform(processes, std::back_inserter(pids), &Proc::SProcessUsage::pid);
    return pids;
}

TEST(ProcessSort, byEachColumn) {
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_NAME, .descending = false}), (std::vector<int32_t>{10, 30, 20}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_PID, .descending = false}), (std::vector<int32_t>{10, 20, 30}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_USER, .descending = false}), (std::vector<int32_t>{10, 20, 30}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_CPU, .descending = true}), (std::vector<int32_t>{10, 20, 30}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_MEMORY, .descending = true}), (std::vector<int32_t>{30, 20, 10}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_NICE, .descending = false}), (std::vector<int32_t>{20, 30, 10}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_THREADS, .descending = true}), (std::vector<int32_t>{10, 30, 20}));
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_SWAP, .descending = true}), (std::vector<int32_t>{10, 20, 30}));

    // the one that started first ran for the longest
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_RUNNING_FOR, .descending = true}), (std::vector<int32_t>{10, 20, 30}));
}

TEST(ProcessSort, tiesByPid) {
    EXPECT_EQ(sorted({.column = PROCESS_COLUMN_CPU, .descending = false}), (std::vector<int32_t>{20, 30, 10}));
}

TEST(ProcessSort, next) {
    const auto BY_NAME = nextSort({.column = PROCESS_COLUMN_CPU, .descending = true}, PROCESS_COLUMN_NAME);
    EXPECT_EQ(BY_NAME.column, PROCESS_COLUMN_NAME);
    EXPECT_FALSE(BY_NAME.descending);

    EXPECT_TRUE(nextSort(BY_NAME, PROCESS_COLUMN_NAME).descending);

    const auto BY_MEMORY = nextSort(BY_NAME, PROCESS_COLUMN_MEMORY);
    EXPECT_EQ(BY_MEMORY.column, PROCESS_COLUMN_MEMORY);
    EXPECT_TRUE(BY_MEMORY.descending);
}

TEST(ProcessSort, groups) {
    CUsers     users;
    auto       groups = Apps::groupByName(PROCESSES);
    const auto SORT   = SProcessSort{.column = PROCESS_COLUMN_MEMORY, .descending = false};

    // two together are bigger than one alone
    groups.emplace_back(Apps::groupByName({{.pid = 40, .name = "delta", .memory = 150}, {.pid = 41, .name = "delta", .memory = 250}}).front());
    sortGroups(groups, SORT, users);

    ASSERT_EQ(groups.size(), 4);
    EXPECT_EQ(groups[0].key, "Alpha");
    EXPECT_EQ(groups[3].key, "delta");
    EXPECT_EQ(groups[3].processes.front().pid, 40);

    // and what's in them too
    sortGroups(groups, {.column = PROCESS_COLUMN_MEMORY, .descending = true}, users);
    EXPECT_EQ(groups[0].key, "delta");
    EXPECT_EQ(groups[0].processes.front().pid, 41);
}
