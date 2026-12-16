#include "i18n/Engine.hpp"
#include "helpers/Memory.hpp"

#include <gtest/gtest.h>

using namespace I18n;

// everything else falls back to it
TEST(I18n, englishHasEverything) {
    initEngine();

    for (uint64_t key = 0; key < TXT_KEY_COUNT; ++key) {
        EXPECT_FALSE(localize("en_US", sc<eTextKeys>(key)).empty()) << "key " << key;
    }
}

TEST(I18n, fallsBackToEnglish) {
    initEngine();

    EXPECT_EQ(localize("xx_XX", TXT_KEY_TITLE), localize("en_US", TXT_KEY_TITLE));
}
