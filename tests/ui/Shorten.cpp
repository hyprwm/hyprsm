#include "ui/Shorten.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(Shorten, fits) {
    EXPECT_EQ(shorten("", 1), "");
    EXPECT_EQ(shorten("abc", 3), "abc");
    EXPECT_EQ(shorten("スクショ", 4), "スクショ");
}

TEST(Shorten, tooLong) {
    EXPECT_EQ(shorten("abcd", 3), "abc…");
    EXPECT_EQ(shorten("ab cd", 3), "ab…");

    // not in the middle of a character
    EXPECT_EQ(shorten("スクショ", 3), "スクシ…");
}

TEST(Shorten, oneLine) {
    EXPECT_EQ(shorten("a\nb\tc", 100), "a b c");
    EXPECT_EQ(shorten("ab\n\ncd", 3), "ab…");
}
