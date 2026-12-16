#include "proc/UnixSockets.hpp"
#include "helpers/Memory.hpp"

#include <gtest/gtest.h>

#include <cstring>
#include <string_view>

#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <linux/sock_diag.h>
#include <linux/unix_diag.h>
#include <sys/socket.h>

using namespace Proc;

// at the end, aligned like netlink wants it
static void append(std::vector<uint8_t>& out, const void* data, size_t size) {
    const auto START = out.size();
    out.resize(START + NLMSG_ALIGN(size));
    std::memcpy(out.data() + START, data, size);
}

static void appendAttribute(std::vector<uint8_t>& out, uint16_t type, const void* data, size_t size) {
    const rtattr ATTRIBUTE = {.rta_len = sc<uint16_t>(RTA_LENGTH(size)), .rta_type = type};
    const auto   START     = out.size();

    out.resize(START + RTA_SPACE(size));
    std::memcpy(out.data() + START, &ATTRIBUTE, sizeof(ATTRIBUTE));
    std::memcpy(out.data() + START + RTA_LENGTH(0), data, size);
}

static void appendSocket(std::vector<uint8_t>& out, uint32_t inode, std::string_view name, uint32_t peer) {
    std::vector<uint8_t> payload;

    const unix_diag_msg  MESSAGE = {.udiag_family = AF_UNIX, .udiag_ino = inode};
    append(payload, &MESSAGE, sizeof(MESSAGE));

    if (!name.empty())
        appendAttribute(payload, UNIX_DIAG_NAME, name.data(), name.size());

    appendAttribute(payload, UNIX_DIAG_PEER, &peer, sizeof(peer));

    const nlmsghdr HEADER = {.nlmsg_len = sc<uint32_t>(NLMSG_HDRLEN + payload.size()), .nlmsg_type = SOCK_DIAG_BY_FAMILY};
    append(out, &HEADER, sizeof(HEADER));
    out.insert(out.end(), payload.begin(), payload.end());
}

static void appendDone(std::vector<uint8_t>& out) {
    const int      ZERO   = 0;
    const nlmsghdr HEADER = {.nlmsg_len = sc<uint32_t>(NLMSG_LENGTH(sizeof(ZERO))), .nlmsg_type = NLMSG_DONE};

    append(out, &HEADER, sizeof(HEADER));
    append(out, &ZERO, sizeof(ZERO));
}

TEST(UnixSockets, parse) {
    std::vector<uint8_t> messages;
    appendSocket(messages, 100, "/run/user/1000/wayland-1", 200);
    appendSocket(messages, 101, std::string_view{"\0/tmp/.X11-unix/X0", 18}, 201);
    appendSocket(messages, 102, "", 300);

    const auto RESULT = parseUnixDiag(messages);
    ASSERT_TRUE(RESULT);
    EXPECT_FALSE(RESULT->done);
    ASSERT_EQ(RESULT->sockets.size(), 3);

    EXPECT_EQ(RESULT->sockets[0].inode, 100);
    EXPECT_EQ(RESULT->sockets[0].path, "/run/user/1000/wayland-1");
    EXPECT_EQ(RESULT->sockets[0].peer, 200);

    // abstract
    EXPECT_EQ(RESULT->sockets[1].path, "@/tmp/.X11-unix/X0");

    // not bound to anything, like most clients
    EXPECT_EQ(RESULT->sockets[2].path, "");
    EXPECT_EQ(RESULT->sockets[2].peer, 300);
}

TEST(UnixSockets, done) {
    std::vector<uint8_t> messages;
    appendSocket(messages, 100, "/a", 200);
    appendDone(messages);

    const auto RESULT = parseUnixDiag(messages);
    ASSERT_TRUE(RESULT);
    EXPECT_TRUE(RESULT->done);
    EXPECT_EQ(RESULT->sockets.size(), 1);
}

TEST(UnixSockets, broken) {
    std::vector<uint8_t> messages;
    appendSocket(messages, 100, "/a", 200);

    // cut in the middle of a message
    messages.resize(messages.size() - 4);
    EXPECT_FALSE(parseUnixDiag(messages));
}

// whatever this machine has, there might be no connected ones in a sandbox
TEST(UnixSockets, readsTheSystem) {
    EXPECT_TRUE(readUnixSockets());
}
