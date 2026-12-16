#include "sampler/NetworkSampler.hpp"

#include <gtest/gtest.h>

using namespace Sampling;

TEST(NetworkSampler, rate) {
    EXPECT_DOUBLE_EQ(rate(1000, 3000, 2), 1000);
    EXPECT_DOUBLE_EQ(rate(1000, 1000, 1), 0);

    // it went down and up again, and no time passed
    EXPECT_DOUBLE_EQ(rate(3000, 1000, 1), 0);
    EXPECT_DOUBLE_EQ(rate(1000, 3000, 0), 0);
}
