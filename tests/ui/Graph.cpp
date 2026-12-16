#include "ui/Graph.hpp"

#include <gtest/gtest.h>

using namespace UI;
using Hyprutils::Math::Vector2D;

TEST(Graph, points) {
    EXPECT_EQ(graphPoints({0, 0.25, 1}, 3), (std::vector<Vector2D>{{0, 1}, {0.5, 0.75}, {1, 0}}));
}

TEST(Graph, newestOnTheRight) {
    EXPECT_EQ(graphPoints({0.5, 1}, 5), (std::vector<Vector2D>{{0.75, 0.5}, {1, 0}}));
}

TEST(Graph, clamped) {
    EXPECT_EQ(graphPoints({-1, 2}, 2), (std::vector<Vector2D>{{0, 1}, {1, 0}}));
}

TEST(Graph, notALine) {
    EXPECT_TRUE(graphPoints({}, 5).empty());
    EXPECT_TRUE(graphPoints({0.5}, 5).empty());
}

TEST(Graph, scaled) {
    EXPECT_EQ(graphPoints({50, 100}, 2, 200), (std::vector<Vector2D>{{0.0, 0.75}, {1.0, 0.5}}));

    // nothing to scale to
    EXPECT_TRUE(graphPoints({50, 100}, 2, 0).empty());
}

TEST(Graph, niceMaximum) {
    EXPECT_DOUBLE_EQ(niceMaximum(0, 1024, 1024), 1024);
    EXPECT_DOUBLE_EQ(niceMaximum(3 * 1024, 1024, 1024), 5 * 1024);
    EXPECT_DOUBLE_EQ(niceMaximum(400.0 * 1024 * 1024, 1024, 1024), 500.0 * 1024 * 1024);
    EXPECT_DOUBLE_EQ(niceMaximum(600.0 * 1024 * 1024, 1024, 1024), 1024.0 * 1024 * 1024);
    EXPECT_DOUBLE_EQ(niceMaximum(1.5e6, 1000, 1000), 2e6);
    EXPECT_DOUBLE_EQ(niceMaximum(999, 1000, 1), 1000);
}
