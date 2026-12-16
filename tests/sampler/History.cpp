#include "sampler/History.hpp"

#include <gtest/gtest.h>

TEST(History, onlyWhatWasPushed) {
    CHistory history(3);
    EXPECT_TRUE(history.values().empty());

    history.push(0.1);
    EXPECT_EQ(history.values(), (std::deque<double>{0.1}));
}

TEST(History, dropsTheOldest) {
    CHistory history(3);

    for (const double value : {0.1, 0.2, 0.3, 0.4}) {
        history.push(value);
    }

    EXPECT_EQ(history.values(), (std::deque<double>{0.2, 0.3, 0.4}));
}
