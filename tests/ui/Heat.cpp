#include "ui/Heat.hpp"
#include "proc/ProcessList.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(Heat, ofColumns) {
    const SHeatScale    SCALE = {.memory = 1000, .diskThroughput = 200, .diskActive = 0.5};
    Proc::SProcessUsage process;
    process.cpu    = 0.3;
    process.memory = 250;
    process.disk   = 100;

    EXPECT_EQ(heat(PROCESS_COLUMN_CPU, process, SCALE), 0.3);
    EXPECT_EQ(heat(PROCESS_COLUMN_MEMORY, process, SCALE), 0.25);

    // half of what the disks did, while they were busy half the time
    EXPECT_EQ(heat(PROCESS_COLUMN_DISK, process, SCALE), 0.25);

    // not known, or not a column with heat
    EXPECT_EQ(heat(PROCESS_COLUMN_GPU, process, SCALE), std::nullopt);
    EXPECT_EQ(heat(PROCESS_COLUMN_PID, process, SCALE), std::nullopt);
    EXPECT_EQ(heat(PROCESS_COLUMN_DISK, process, {}), std::nullopt);
}

TEST(Heat, color) {
    EXPECT_FALSE(heatColor(0));
    EXPECT_FALSE(heatColor(0.09));

    const auto COLD = heatColor(0.1);
    const auto HOT  = heatColor(1);
    ASSERT_TRUE(COLD && HOT);

    // yellow to red, and stronger
    EXPECT_GT(COLD->g, HOT->g);
    EXPECT_LT(COLD->a, HOT->a);

    // more than all of it is all of it
    EXPECT_EQ(heatColor(5), HOT);
}
