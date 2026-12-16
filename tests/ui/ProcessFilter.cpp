#include "ui/ProcessFilter.hpp"
#include "apps/Groups.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(ProcessFilter, matches) {
    const Proc::SProcessUsage PROCESS = {.pid = 1234, .name = "Hyprland"};

    EXPECT_TRUE(processMatches(PROCESS, ""));
    EXPECT_TRUE(processMatches(PROCESS, "  "));
    EXPECT_TRUE(processMatches(PROCESS, "hypr"));
    EXPECT_TRUE(processMatches(PROCESS, "LAND"));
    EXPECT_TRUE(processMatches(PROCESS, "1234"));

    EXPECT_FALSE(processMatches(PROCESS, "123"));
    EXPECT_FALSE(processMatches(PROCESS, "zen"));
}

TEST(ProcessFilter, groups) {
    auto groups = Apps::groupApps(
                      {
                          {.pid = 10, .parent = 1, .name = "kitty"},
                          {.pid = 11, .parent = 10, .name = "bash"},
                          {.pid = 12, .parent = 10, .name = "htop"},
                          {.pid = 20, .parent = 1, .name = "zen"},
                      },
                      {10, 20})
                      .apps;

    // the group's own name keeps all of it
    auto byName = groups;
    filterGroups(byName, "kitty");
    ASSERT_EQ(byName.size(), 1);
    EXPECT_EQ(byName[0].processes.size(), 3);

    // otherwise only what matches in it
    auto byProcess = groups;
    filterGroups(byProcess, "htop");
    ASSERT_EQ(byProcess.size(), 1);
    ASSERT_EQ(byProcess[0].processes.size(), 1);
    EXPECT_EQ(byProcess[0].processes[0].pid, 12);

    auto nothing = groups;
    filterGroups(nothing, "firefox");
    EXPECT_TRUE(nothing.empty());
}
