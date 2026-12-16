#include "proc/Process.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>

using namespace Proc;

TEST(Process, stat) {
    const auto RESULT = parseProcessStat("1234 (my (odd) name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 150 50 0 0 20 0 1 0 12345 123456789 2000 18446744073709551615\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->name, "my (odd) name");
    EXPECT_EQ(RESULT->cpuTime, 200);
}

TEST(Process, brokenStat) {
    EXPECT_FALSE(parseProcessStat(""));
    EXPECT_FALSE(parseProcessStat("1234 (name S 1 2 3"));
    EXPECT_FALSE(parseProcessStat("1234 (name) S 1 1234"));
    EXPECT_FALSE(parseProcessStat("1234 (name) S 1 1234 1234 0 -1 4194560 1000 0 0 0 x 50 0 0"));
}

TEST(Process, status) {
    const auto RESULT = parseProcessStatus("Name:\tbash\n"
                                           "Uid:\t1000\t1001\t1000\t1000\n"
                                           "Gid:\t100\t100\t100\t100\n"
                                           "VmRSS:\t    4096 kB\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->uid, 1001);
    EXPECT_EQ(RESULT->memory, 4096ULL * 1024);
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
}
