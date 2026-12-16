#include "proc/Network.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Network, stats) {
    const auto RESULT = parseNetworkStats("Inter-|   Receive                                                |  Transmit\n"
                                          " face |bytes    packets errs drop fifo frame compressed multicast|bytes    packets errs drop fifo colls carrier compressed\n"
                                          "    lo: 276686215 1583157    0    0    0     0          0         0 276686215 1583157    0    0    0     0       0          0\n"
                                          "enp10s0: 12659509733 9474073    0 11646    0     0          0      3826 879915915 2986847    0    4    0     0       0          0\n"
                                          "wlp9s0:       0       0    0    0    0     0          0         0        0       0    0    0    0     0       0          0\n");

    // without loopback
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].name, "enp10s0");
    EXPECT_EQ(RESULT[0].received, 12659509733ULL);
    EXPECT_EQ(RESULT[0].sent, 879915915ULL);

    EXPECT_EQ(RESULT[1].name, "wlp9s0");
}

// the name right next to the number, which a long one is
TEST(Network, noSpace) {
    const auto RESULT = parseNetworkStats("averylongname0:123 1 0 0 0 0 0 0 456 1 0 0 0 0 0 0\n");
    ASSERT_EQ(RESULT.size(), 1);

    EXPECT_EQ(RESULT[0].received, 123);
    EXPECT_EQ(RESULT[0].sent, 456);
}

TEST(Network, wireless) {
    const auto RESULT = parseWireless("Inter-| sta-|   Quality        |   Discarded packets               | Missed | WE\n"
                                      " face | tus | link level noise |  nwid  crypt   frag  retry   misc | beacon | 22\n"
                                      "wlan0: 0000   56.  -54.  -256        0      0      0      0      0        0\n"
                                      " wlp2s0: 0000   35   -75   -256        0      0      0      0      0        0\n");
    ASSERT_EQ(RESULT.size(), 2);

    ASSERT_TRUE(RESULT.contains("wlan0"));
    EXPECT_DOUBLE_EQ(RESULT.at("wlan0").quality, 0.8);
    EXPECT_EQ(RESULT.at("wlan0").level, -54);

    // without the '.' of new ones
    ASSERT_TRUE(RESULT.contains("wlp2s0"));
    EXPECT_DOUBLE_EQ(RESULT.at("wlp2s0").quality, 0.5);
    EXPECT_EQ(RESULT.at("wlp2s0").level, -75);
}

TEST(Network, noWireless) {
    EXPECT_TRUE(parseWireless("").empty());
    EXPECT_TRUE(parseWireless("wlan0: 0000 x. -54.\n").empty());
}
