#include "proc/Process.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>

using namespace Proc;

TEST(Process, stat) {
    const auto RESULT = parseProcessStat("1234 (my (odd) name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0 20 0 1 0 12345 123456789 2000 18446744073709551615\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->name, "my (odd) name");
    EXPECT_EQ(RESULT->parent, 1);
    EXPECT_EQ(RESULT->cpuTime, 200);
    EXPECT_EQ(RESULT->threads, 1);
    EXPECT_EQ(RESULT->nice, 0);
    EXPECT_EQ(RESULT->startTime, 12345);
    EXPECT_EQ(RESULT->state, 'S');
    EXPECT_FALSE(RESULT->kernel);
}

TEST(Process, niceStat) {
    const auto RESULT = parseProcessStat("1234 (name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0 39 19 1 0 12345 123456789 2000\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->nice, 19);

    const auto NEGATIVE = parseProcessStat("1234 (name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0 10 -10 1 0 12345 123456789 2000\n");
    ASSERT_TRUE(NEGATIVE);

    EXPECT_EQ(NEGATIVE->nice, -10);
}

TEST(Process, kernelThreadStat) {
    const auto RESULT = parseProcessStat("2 (kthreadd) S 0 0 0 0 -1 2129984 0 0 0 0 0 1 0 0 20 0 1 0 2 0 0 18446744073709551615\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->parent, 0);
    EXPECT_TRUE(RESULT->kernel);
}

TEST(Process, brokenStat) {
    EXPECT_FALSE(parseProcessStat(""));
    EXPECT_FALSE(parseProcessStat("1234 (name S 1 2 3"));
    EXPECT_FALSE(parseProcessStat("1234 (name) S 1 1234"));
    EXPECT_FALSE(parseProcessStat("1234 (name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 x 50 0 0 20 0 1"));
    EXPECT_FALSE(parseProcessStat("1234 (name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0"));
}

TEST(Process, status) {
    const auto RESULT = parseProcessStatus("Name:\tbash\n"
                                           "Uid:\t1000\t1001\t1000\t1000\n"
                                           "Gid:\t100\t100\t100\t100\n"
                                           "VmRSS:\t    4096 kB\n"
                                           "VmSwap:\t     512 kB\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->uid, 1001);
    EXPECT_EQ(RESULT->memory, 4096ULL * 1024);
    EXPECT_EQ(RESULT->swap, 512ULL * 1024);
}

TEST(Process, kernelThreadStatus) {
    const auto RESULT = parseProcessStatus("Name:\tkthreadd\nUid:\t0\t0\t0\t0\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->uid, 0);
    EXPECT_EQ(RESULT->memory, 0);
}

TEST(Process, brokenStatus) {
    EXPECT_FALSE(parseProcessStatus(""));
    EXPECT_FALSE(parseProcessStatus("Name:\tbash\nVmRSS:\t4096 kB\n"));
}

TEST(Process, findsItself) {
    const auto SELF      = std::stoi(std::filesystem::read_symlink("/proc/self").string());
    const auto PROCESSES = readProcesses();

    const auto IT = std::ranges::find(PROCESSES, SELF, &SProcess::pid);
    ASSERT_NE(IT, PROCESSES.end());

    EXPECT_EQ(IT->name, "hyprsm_tests");
    EXPECT_GT(IT->memory, 0);
    EXPECT_FALSE(IT->kernel);
    EXPECT_GT(IT->parent, 0);
}

TEST(Process, cutNames) {
    using namespace std::string_view_literals;

    EXPECT_EQ(processName("dbus-broker-lau", "/nix/store/abc-dbus-broker-37/bin/dbus-broker-launch\0--scope\0user\0"sv), "dbus-broker-launch");

    // not cut, or something else
    EXPECT_EQ(processName("bash", "/bin/bash-but-longer\0"sv), "bash");
    EXPECT_EQ(processName("Isolated Web Co", "/usr/lib/firefox/firefox\0-contentproc\0"sv), "Isolated Web Co");

    // kernel threads
    EXPECT_EQ(processName("kworker/u132:16", ""), "kworker/u132:16");

    // all of the arguments in argv[0]
    EXPECT_EQ(processName("tutanota-deskto", "/opt/tutanota-desktop --enable-features=UseOzonePlatform --ozone-platform=wayland"), "tutanota-desktop");
}

TEST(Process, nixWrappers) {
    using namespace std::string_view_literals;

    EXPECT_EQ(processName(".Hyprland-wrapp", "Hyprland\0"sv), "Hyprland");
    EXPECT_EQ(processName(".gnome-keyring-", "/nix/store/abc-gnome-keyring-50.0/bin/gnome-keyring-daemon\0--start\0"sv), "gnome-keyring-daemon");
    EXPECT_EQ(processName(".foo-wrapped", "/run/current-system/sw/bin/foo\0"sv), "foo");

    // argv[0] is the wrapped one, or a wrapper of a wrapper
    EXPECT_EQ(processName(".opencode-wrapp", "/nix/store/abc-opencode/bin/.opencode-wrapped\0"sv), "opencode");
    EXPECT_EQ(processName(".thunderbird-wr", "/nix/store/abc-thunderbird/bin/.thunderbird-wrapped_\0"sv), "thunderbird");

    // argv[0] is something else, e.g. an interpreter
    EXPECT_EQ(processName(".open-webui-wra", "/nix/store/abc-python3/bin/python3.12\0"sv), "open-webui");
    EXPECT_EQ(processName(".foo-wrapped", "bar\0"sv), "foo");
    EXPECT_EQ(processName(".keepassxc-prox", "/nix/store/abc-keepassxc/bin/keepassxc-proxy\0"sv), "keepassxc-proxy");

    // not a wrapper
    EXPECT_EQ(processName(".hidden-thing", "/home/a/.hidden-thing\0"sv), ".hidden-thing");
}
