#include "proc/Users.hpp"

#include <gtest/gtest.h>

TEST(Users, root) {
    CUsers users;

    EXPECT_EQ(users.name(0), "root");
}

TEST(Users, nobodyHasIt) {
    CUsers users;

    EXPECT_EQ(users.name(4'000'000'000), "4000000000");
}
