#include "ui/MemoryView.hpp"
#include "proc/MemInfo.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(MemoryView, composition) {
    const auto RESULT = memoryComposition({.total = 1000, .free = 100, .cached = 400, .modified = 50});

    EXPECT_EQ(RESULT.inUse, 500);
    EXPECT_EQ(RESULT.modified, 50);
    EXPECT_EQ(RESULT.cached, 350);
    EXPECT_EQ(RESULT.free, 100);
}

// the counts aren't read at the same moment, it still adds up
TEST(MemoryView, compositionAddsUp) {
    const auto RESULT = memoryComposition({.total = 1000, .free = 300, .cached = 800, .modified = 900});

    EXPECT_EQ(RESULT.inUse + RESULT.modified + RESULT.cached + RESULT.free, 1000);
    EXPECT_EQ(RESULT.inUse, 0);
}
