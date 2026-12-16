#include "info/Readable.hpp"

#include <gtest/gtest.h>

using namespace Info;

TEST(Readable, size) {
    EXPECT_EQ(readableSize(0), "0 B");
    EXPECT_EQ(readableSize(1023), "1023 B");
    EXPECT_EQ(readableSize(1024), "1.0 KiB");
    EXPECT_EQ(readableSize(1536), "1.5 KiB");
    EXPECT_EQ(readableSize(1'048'524), "1023.9 KiB");
    EXPECT_EQ(readableSize(1'048'525), "1.0 MiB");
    EXPECT_EQ(readableSize(3'650'722'201), "3.4 GiB");
    EXPECT_EQ(readableSize(2'251'799'813'685'248), "2048.0 TiB");
}

TEST(Readable, percent) {
    EXPECT_EQ(readablePercent(0), "0.0%");
    EXPECT_EQ(readablePercent(0.125), "12.5%");
    EXPECT_EQ(readablePercent(1), "100.0%");
}
