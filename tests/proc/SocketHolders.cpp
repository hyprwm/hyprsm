#include "proc/SocketHolders.hpp"

#include <gtest/gtest.h>

#include <filesystem>

#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

using namespace Proc;

TEST(SocketHolders, link) {
    EXPECT_EQ(parseSocketLink("socket:[123]"), 123);

    EXPECT_EQ(parseSocketLink("pipe:[123]"), std::nullopt);
    EXPECT_EQ(parseSocketLink("/dev/null"), std::nullopt);
    EXPECT_EQ(parseSocketLink("socket:[12"), std::nullopt);
}

// one of our own
TEST(SocketHolders, findsItself) {
    int fds[2] = {-1, -1};
    ASSERT_EQ(socketpair(AF_UNIX, SOCK_STREAM, 0, fds), 0);

    struct stat info = {};
    ASSERT_EQ(fstat(fds[0], &info), 0);

    const auto SELF   = std::stoi(std::filesystem::read_symlink("/proc/self").string());
    const auto RESULT = socketHolders({info.st_ino});

    close(fds[0]);
    close(fds[1]);

    ASSERT_TRUE(RESULT.contains(info.st_ino));
    EXPECT_EQ(RESULT.at(info.st_ino), std::vector<int32_t>{SELF});
}
