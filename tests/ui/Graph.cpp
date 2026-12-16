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
