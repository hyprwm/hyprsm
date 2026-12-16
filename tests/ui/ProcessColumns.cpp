#include "ui/ProcessColumns.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(ProcessColumns, defaults) {
    const auto COLUMNS = defaultProcessColumns();

    EXPECT_TRUE(COLUMNS.test(PROCESS_COLUMN_NAME));
    EXPECT_TRUE(COLUMNS.test(PROCESS_COLUMN_CPU));
    EXPECT_FALSE(COLUMNS.test(PROCESS_COLUMN_SWAP));
    EXPECT_FALSE(COLUMNS.test(PROCESS_COLUMN_RUNNING_FOR));
}

// what's hidden after a column takes no room
TEST(ProcessColumns, spanOfShown) {
    auto       columns = defaultProcessColumns();
    const auto BEFORE  = processColumnSpan(PROCESS_COLUMN_CPU, columns);

    columns.set(PROCESS_COLUMN_SWAP);
    const auto WITH_SWAP = processColumnSpan(PROCESS_COLUMN_CPU, columns);

    EXPECT_GT(WITH_SWAP.right, BEFORE.right);
    EXPECT_DOUBLE_EQ(WITH_SWAP.width, BEFORE.width);

    // ones before it don't move it
    columns.set(PROCESS_COLUMN_NICE);
    EXPECT_DOUBLE_EQ(processColumnSpan(PROCESS_COLUMN_CPU, columns).right, WITH_SWAP.right);
}

TEST(ProcessColumns, lastEndsWithTheRow) {
    const auto SPAN = processColumnSpan(PROCESS_COLUMN_GPU, defaultProcessColumns());
    EXPECT_DOUBLE_EQ(SPAN.right, 0);

    // with the disk and the gpu hidden, the memory is the last one
    auto columns = defaultProcessColumns();
    columns.reset(PROCESS_COLUMN_GPU);
    columns.reset(PROCESS_COLUMN_DISK);
    EXPECT_DOUBLE_EQ(processColumnSpan(PROCESS_COLUMN_MEMORY, columns).right, 0);
}
