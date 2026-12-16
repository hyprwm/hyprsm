#include "proc/DrmClients.hpp"

#include <gtest/gtest.h>

using namespace Proc;

TEST(DrmClients, fdinfo) {
    const auto RESULT = parseDrmFdinfo("pos:\t0\n"
                                       "flags:\t02100002\n"
                                       "drm-driver:\tamdgpu\n"
                                       "drm-client-id:\t1573\n"
                                       "drm-total-gtt:\t141328 KiB\n"
                                       "drm-total-vram:\t6491568 KiB\n"
                                       "drm-engine-gfx:\t4922310465627 ns\n"
                                       "drm-engine-compute:\t100 ns\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->id, 1573);
    EXPECT_EQ(RESULT->vram, 6491568ULL * 1024);
    ASSERT_EQ(RESULT->engines.size(), 2);
    EXPECT_EQ(RESULT->engines.at("gfx"), 4922310465627ULL);
    EXPECT_EQ(RESULT->engines.at("compute"), 100);
}

// older kernels call it drm-memory-vram, and some sizes are in MiB
TEST(DrmClients, olderFdinfo) {
    const auto RESULT = parseDrmFdinfo("drm-client-id:\t939\ndrm-memory-vram:\t12 MiB\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->vram, 12ULL * 1024 * 1024);
    EXPECT_TRUE(RESULT->engines.empty());
}

TEST(DrmClients, notAGpu) {
    EXPECT_FALSE(parseDrmFdinfo("pos:\t0\nflags:\t02\nmnt_id:\t15\n"));
}

TEST(DrmClients, busy) {
    const std::unordered_map<std::string, uint64_t> BEFORE = {{"gfx", 1'000'000'000}, {"compute", 0}};
    const std::unordered_map<std::string, uint64_t> AFTER  = {{"gfx", 1'500'000'000}, {"compute", 250'000'000}};

    // the busiest one, over 2 seconds
    EXPECT_DOUBLE_EQ(drmBusy(BEFORE, AFTER, 2), 0.25);

    // a new engine has nothing to compare to, and no time passed
    EXPECT_DOUBLE_EQ(drmBusy({}, AFTER, 1), 0);
    EXPECT_DOUBLE_EQ(drmBusy(BEFORE, AFTER, 0), 0);
}
