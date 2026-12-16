#include "apps/Groups.hpp"

#include <gtest/gtest.h>

#include <algorithm>

using namespace Apps;

static Proc::SProcessUsage process(int32_t pid, int32_t parent, std::string&& name, double cpu = 0, uint64_t memory = 0) {
    return {.pid = pid, .parent = parent, .name = std::move(name), .uid = 1000, .cpu = cpu, .memory = memory};
}

static std::vector<int32_t> pids(const std::vector<Proc::SProcessUsage>& processes) {
    std::vector<int32_t> result;
    std::ranges::transform(processes, std::back_inserter(result), &Proc::SProcessUsage::pid);
    return result;
}

TEST(Groups, apps) {
    // 1 is init, 10 a terminal with a shell, which started a browser (30) with a helper. 50 is something in the background
    const auto RESULT = groupApps(
        {
            process(1, 0, "init"),
            process(11, 10, "bash", 0.1, 100),
            process(10, 1, "kitty", 0.2, 200),
            process(30, 11, "zen"),
            process(31, 30, "Isolated Web Co"),
            process(50, 1, "pipewire"),
        },
        {10, 30});

    ASSERT_EQ(RESULT.apps.size(), 2);

    // the app first, whatever order they came in
    EXPECT_EQ(RESULT.apps[0].key, "10");
    EXPECT_EQ(pids(RESULT.apps[0].processes), (std::vector<int32_t>{10, 11}));
    EXPECT_EQ(RESULT.apps[0].summary.name, "kitty");
    EXPECT_DOUBLE_EQ(RESULT.apps[0].summary.cpu, 0.3);
    EXPECT_EQ(RESULT.apps[0].summary.memory, 300);

    EXPECT_EQ(RESULT.apps[1].key, "30");
    EXPECT_EQ(pids(RESULT.apps[1].processes), (std::vector<int32_t>{30, 31}));

    EXPECT_EQ(pids(RESULT.rest), (std::vector<int32_t>{1, 50}));
}

TEST(Groups, goneApp) {
    // 10 was an app, but it's gone: what it started isn't lost
    const auto RESULT = groupApps({process(11, 10, "helper")}, {10});

    EXPECT_TRUE(RESULT.apps.empty());
    EXPECT_EQ(pids(RESULT.rest), (std::vector<int32_t>{11}));
}

TEST(Groups, byName) {
    const auto RESULT = groupByName({
        process(1, 0, "bwrap", 0.1, 10),
        process(2, 0, "pipewire"),
        process(3, 0, "bwrap", 0.2, 20),
    });

    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].key, "bwrap");
    EXPECT_EQ(pids(RESULT[0].processes), (std::vector<int32_t>{1, 3}));
    EXPECT_DOUBLE_EQ(RESULT[0].summary.cpu, 0.3);
    EXPECT_EQ(RESULT[0].summary.memory, 30);

    EXPECT_EQ(pids(RESULT[1].processes), (std::vector<int32_t>{2}));
}

// what's known of any of them adds up
TEST(Groups, summaries) {
    auto a      = process(1, 0, "x");
    a.disk      = 100;
    a.gpu       = 0.25;
    a.swap      = 10;
    a.threads   = 3;
    a.nice      = 5;
    a.startTime = 100;
    auto b      = process(2, 0, "x");
    b.disk      = 50;
    b.swap      = 20;
    b.threads   = 4;
    b.nice      = -5;
    b.startTime = 200;

    const auto RESULT = groupByName({a, b, process(3, 0, "y")});
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].summary.disk, 150);
    EXPECT_EQ(RESULT[0].summary.gpu, 0.25);
    EXPECT_EQ(RESULT[0].summary.swap, 30);
    EXPECT_EQ(RESULT[0].summary.threads, 7);
    EXPECT_EQ(RESULT[1].summary.disk, std::nullopt);

    // what can't be added up is the first one's
    EXPECT_EQ(RESULT[0].summary.nice, 5);
    EXPECT_EQ(RESULT[0].summary.startTime, 100);
}
