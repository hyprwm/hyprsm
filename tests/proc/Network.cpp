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
