#include "proc/File.hpp"

#include <gtest/gtest.h>

TEST(File, reads) {
    EXPECT_TRUE(Proc::readFile("/proc/self/stat"));
    EXPECT_FALSE(Proc::readFile("/nonexistent"));
}

// it's opened, but reading it fails
TEST(File, failsToRead) {
    EXPECT_FALSE(Proc::readFile("/proc/self/mem"));
}
