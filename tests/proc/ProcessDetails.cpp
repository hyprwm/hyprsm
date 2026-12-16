#include "proc/ProcessDetails.hpp"

#include <gtest/gtest.h>

#include <filesystem>

using namespace Proc;

constexpr std::string_view STAT = "1234 (my (odd) name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0 20 -5 3 0 2967102 123456789 2000 18446744073709551615 "
                                  "1 1 0 0 0 0 0 0 0 0 0 0 17 5 0 0 0 0 0\n";

TEST(ProcessDetails, scheduling) {
    const auto RESULT = parseScheduling(STAT);
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->state, 'S');
    EXPECT_EQ(RESULT->parent, 1);
    EXPECT_EQ(RESULT->priority, 20);
    EXPECT_EQ(RESULT->nice, -5);
    EXPECT_EQ(RESULT->threads, 3);
    EXPECT_EQ(RESULT->cpuTime, 200);
    EXPECT_EQ(RESULT->startTime, 2967102);
    EXPECT_EQ(RESULT->policy, 0);
}

TEST(ProcessDetails, brokenScheduling) {
    EXPECT_FALSE(parseScheduling(""));
    EXPECT_FALSE(parseScheduling("1234 (name) S 1 1234"));
}

TEST(ProcessDetails, memory) {
    const auto RESULT = parseProcessMemory("VmSize:\t   19752 kB\n"
                                           "VmHWM:\t    4984 kB\n"
                                           "RssAnon:\t     744 kB\n"
                                           "RssFile:\t    4240 kB\n"
                                           "RssShmem:\t      16 kB\n"
                                           "VmSwap:\t       8 kB\n"
                                           "voluntary_ctxt_switches:\t12\n"
                                           "nonvoluntary_ctxt_switches:\t3\n");

    EXPECT_EQ(RESULT.virtualSize, 19752 * 1024);
    EXPECT_EQ(RESULT.peakResident, 4984 * 1024);
    EXPECT_EQ(RESULT.residentAnonymous, 744 * 1024);
    EXPECT_EQ(RESULT.residentFile, 4240 * 1024);
    EXPECT_EQ(RESULT.residentShared, 16 * 1024);
    EXPECT_EQ(RESULT.swap, 8 * 1024);
    EXPECT_EQ(RESULT.voluntarySwitches, 12);
    EXPECT_EQ(RESULT.involuntarySwitches, 3);
}

TEST(ProcessDetails, io) {
    const auto RESULT = parseProcessIo("rchar: 8971\nwchar: 8\nread_bytes: 4096\nwrite_bytes: 8192\ncancelled_write_bytes: 0\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->read, 4096);
    EXPECT_EQ(RESULT->written, 8192);

    // someone else's
    EXPECT_FALSE(parseProcessIo(""));
}

TEST(ProcessDetails, commandLine) {
    using namespace std::string_view_literals;

    EXPECT_EQ(parseCommandLine("/bin/bash\0-c\0echo hi\0"sv), "/bin/bash -c echo hi");
    EXPECT_EQ(parseCommandLine(""), "");
}

// one of our own, all of it can be read
TEST(ProcessDetails, readsItself) {
    const auto SELF   = std::stoi(std::filesystem::read_symlink("/proc/self").string());
    const auto RESULT = readProcessDetails(SELF);
    ASSERT_TRUE(RESULT);

    EXPECT_GT(RESULT->scheduling.threads, 0);
    EXPECT_GT(RESULT->memory.virtualSize, 0);
    EXPECT_TRUE(RESULT->openFiles);
    EXPECT_TRUE(RESULT->commandLine.contains("hyprsm_tests"));
    EXPECT_FALSE(RESULT->executable.empty());
}
