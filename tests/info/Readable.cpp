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

TEST(Readable, speed) {
    EXPECT_EQ(readableSpeed(4'385'015), "4.39 GHz");
    EXPECT_EQ(readableSpeed(800'000), "800 MHz");
}

TEST(Readable, duration) {
    EXPECT_EQ(readableDuration(0), "0:00:00:00");
    EXPECT_EQ(readableDuration(26213.66), "0:07:16:53");
    EXPECT_EQ(readableDuration((3 * 86400) + (4 * 3600) + (5 * 60) + 6), "3:04:05:06");
}

TEST(Readable, byteRate) {
    EXPECT_EQ(readableByteRate(0), "0 B/s");
    EXPECT_EQ(readableByteRate(13'002'342), "12.4 MiB/s");
    EXPECT_EQ(readableByteRate(-1), "0 B/s");
}

TEST(Readable, bitRate) {
    EXPECT_EQ(readableBitRate(0), "0 bps");
    EXPECT_EQ(readableBitRate(100), "800 bps");
    EXPECT_EQ(readableBitRate(11'787'500), "94.3 Mbps");
    EXPECT_EQ(readableBitRate(125'000'000), "1.0 Gbps");
}

TEST(Readable, temperatureAndPower) {
    EXPECT_EQ(readableTemperature(54.4), "54 °C");
    EXPECT_EQ(readablePower(45.25), "45.2 W");
}
