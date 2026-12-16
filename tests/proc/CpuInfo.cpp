#include "proc/CpuInfo.hpp"

#include <gtest/gtest.h>

using namespace Proc;

// two cores with two threads each
constexpr std::string_view CPUINFO = "processor\t: 0\n"
                                     "model name\t: AMD Ryzen 9 9950X 16-Core Processor\n"
                                     "physical id\t: 0\n"
                                     "core id\t\t: 0\n"
                                     "\n"
                                     "processor\t: 1\n"
                                     "model name\t: AMD Ryzen 9 9950X 16-Core Processor\n"
                                     "physical id\t: 0\n"
                                     "core id\t\t: 1\n"
                                     "\n"
                                     "processor\t: 2\n"
                                     "physical id\t: 0\n"
                                     "core id\t\t: 0\n"
                                     "\n"
                                     "processor\t: 3\n"
                                     "physical id\t: 0\n"
                                     "core id\t\t: 1\n";

TEST(CpuInfo, cpuinfo) {
    const auto RESULT = parseCpuInfo(CPUINFO);

    EXPECT_EQ(RESULT.name, "AMD Ryzen 9 9950X 16-Core Processor");
    EXPECT_EQ(RESULT.cores, 2);
    EXPECT_EQ(RESULT.threads, 4);
}

// e.g. arm, or a virtual machine
TEST(CpuInfo, notMuchSaid) {
    const auto RESULT = parseCpuInfo("processor\t: 0\nBogoMIPS\t: 50.00\n\nprocessor\t: 1\n");

    EXPECT_EQ(RESULT.name, "");
    EXPECT_EQ(RESULT.cores, 2);
    EXPECT_EQ(RESULT.threads, 2);
}

TEST(CpuInfo, cacheSize) {
    EXPECT_EQ(parseCacheSize("48K"), 48 * 1024);
    EXPECT_EQ(parseCacheSize("32M"), 32ULL * 1024 * 1024);
    EXPECT_EQ(parseCacheSize("512"), 512);
    EXPECT_EQ(parseCacheSize("K"), std::nullopt);
}

TEST(CpuInfo, uptime) {
    EXPECT_DOUBLE_EQ(*parseUptime("26213.66 793567.28\n"), 26213.66);
    EXPECT_EQ(parseUptime(""), std::nullopt);
}

// whatever this machine has
TEST(CpuInfo, readsTheSystem) {
    const auto RESULT = readCpuInfo();

    EXPECT_GT(RESULT.threads, 0);
    EXPECT_GE(RESULT.threads, RESULT.cores);
    EXPECT_TRUE(readUptime());
}
