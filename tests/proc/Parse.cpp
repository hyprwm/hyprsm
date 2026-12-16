#include "proc/Parse.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Parse, words) {
    EXPECT_EQ(words("cpu  1 2\t3 "), (std::vector<std::string_view>{"cpu", "1", "2", "3"}));
    EXPECT_TRUE(words(" \t ").empty());

    // e.g. a value in sysfs
    EXPECT_EQ(words("5756452\n"), (std::vector<std::string_view>{"5756452"}));
}

TEST(Parse, lines) {
    EXPECT_EQ(lines("a\n\nb c\n"), (std::vector<std::string_view>{"a", "b c"}));
}

TEST(Parse, number) {
    EXPECT_EQ(number("123"), 123);
    EXPECT_EQ(number("18446744073709551615"), UINT64_MAX);
    EXPECT_EQ(number("12a"), std::nullopt);
    EXPECT_EQ(number("-1"), std::nullopt);
    EXPECT_EQ(number(""), std::nullopt);
}

TEST(Parse, signedNumber) {
    EXPECT_EQ(signedNumber("-20"), -20);
    EXPECT_EQ(signedNumber("19"), 19);
    EXPECT_EQ(signedNumber("1x"), std::nullopt);
}
