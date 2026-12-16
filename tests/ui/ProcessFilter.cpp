#include "ui/ProcessFilter.hpp"
#include "apps/Groups.hpp"
#include "proc/Users.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(ProcessFilter, matches) {
    const Proc::SProcessUsage PROCESS = {.pid = 1234, .name = "Hyprland", .commandLine = "/nix/store/abc-hyprland/bin/Hyprland --config /home/vaxry/hypr.conf"};

    EXPECT_TRUE(processMatches(PROCESS, "vaxry", ""));
    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "  "));
    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "hypr"));
    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "LAND"));
    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "1234"));

    EXPECT_FALSE(processMatches(PROCESS, "vaxry", "123"));
    EXPECT_FALSE(processMatches(PROCESS, "vaxry", "zen"));
}

TEST(ProcessFilter, commandLine) {
    const Proc::SProcessUsage PROCESS = {.pid = 1234, .name = "python3", .commandLine = "python3 -m http.server 8080"};

    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "http.server"));
    EXPECT_TRUE(processMatches(PROCESS, "vaxry", "8080"));
    EXPECT_FALSE(processMatches(PROCESS, "vaxry", "9090"));
}

// only the whole name, a part of it would match most of everything
TEST(ProcessFilter, user) {
    const Proc::SProcessUsage PROCESS = {.pid = 1, .name = "systemd"};

    EXPECT_TRUE(processMatches(PROCESS, "root", "root"));
    EXPECT_TRUE(processMatches(PROCESS, "root", "ROOT"));
    EXPECT_FALSE(processMatches(PROCESS, "root", "roo"));
}

TEST(ProcessFilter, groups) {
    CUsers users;
    auto   groups = Apps::groupApps(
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
    filterGroups(byName, "kitty", users);
    ASSERT_EQ(byName.size(), 1);
    EXPECT_EQ(byName[0].processes.size(), 3);

    // otherwise only what matches in it
    auto byProcess = groups;
    filterGroups(byProcess, "htop", users);
    ASSERT_EQ(byProcess.size(), 1);
    ASSERT_EQ(byProcess[0].processes.size(), 1);
    EXPECT_EQ(byProcess[0].processes[0].pid, 12);

    auto nothing = groups;
    filterGroups(nothing, "firefox", users);
    EXPECT_TRUE(nothing.empty());
}
