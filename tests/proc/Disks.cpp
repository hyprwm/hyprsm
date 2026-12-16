#include "proc/Disks.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(Disks, stats) {
    const auto RESULT = parseDiskStats(" 259       0 nvme0n1 533705 274068 47170052 65817 1184133 1609358 100874923 1247833 0 521600 1313650 0 0 0 0 0 0\n"
                                       " 259       1 nvme0n1p1 2155 1649 326898 318 331 486 5771 142 0 157 460 0 0 0 0 0 0\n"
                                       "   7       0 loop0 0 0 0 0 0 0 0 0 0 0 0\n"
                                       "broken\n");
    ASSERT_EQ(RESULT.size(), 3);

    EXPECT_EQ(RESULT[0].name, "nvme0n1");
    EXPECT_EQ(RESULT[0].reads, 533705);
    EXPECT_EQ(RESULT[0].readBytes, 47170052ULL * 512);
    EXPECT_EQ(RESULT[0].readTime, 65817);
    EXPECT_EQ(RESULT[0].writes, 1184133);
    EXPECT_EQ(RESULT[0].writtenBytes, 100874923ULL * 512);
    EXPECT_EQ(RESULT[0].writeTime, 1247833);
    EXPECT_EQ(RESULT[0].busyTime, 521600);

    EXPECT_EQ(RESULT[1].name, "nvme0n1p1");
}

TEST(Disks, mountInfo) {
    const auto RESULT = parseMountInfo("42 1 259:2 / / rw,relatime shared:1 - ext4 /dev/nvme0n1p2 rw\n"
                                       "50 42 8:1 / /mnt/my\\040disk rw,relatime shared:9 master:1 - btrfs /dev/sda1 rw\n"
                                       "broken line\n");
    ASSERT_EQ(RESULT.size(), 2);

    EXPECT_EQ(RESULT[0].device, "259:2");
    EXPECT_EQ(RESULT[0].mountPoint, "/");
    EXPECT_EQ(RESULT[0].type, "ext4");

    // optional fields before the separator, and a space in it
    EXPECT_EQ(RESULT[1].mountPoint, "/mnt/my disk");
    EXPECT_EQ(RESULT[1].type, "btrfs");
}
