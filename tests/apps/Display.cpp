#include "apps/Display.hpp"
#include "proc/UnixSockets.hpp"

#include <gtest/gtest.h>

using namespace Apps;

TEST(Display, sockets) {
    EXPECT_EQ(displaySockets("wayland-1", "/run/user/1000", ":0"), (std::vector<std::string>{"/run/user/1000/wayland-1", "/tmp/.X11-unix/X0", "@/tmp/.X11-unix/X0"}));
    EXPECT_EQ(displaySockets("/tmp/wl", "/run/user/1000", ":1.0"), (std::vector<std::string>{"/tmp/wl", "/tmp/.X11-unix/X1", "@/tmp/.X11-unix/X1"}));
}

TEST(Display, defaultsAndNothing) {
    // without X11, or with a remote one
    EXPECT_EQ(displaySockets("", "/run/user/1000", ""), (std::vector<std::string>{"/run/user/1000/wayland-0"}));
    EXPECT_EQ(displaySockets("wayland-1", "/run/user/1000", "host:0"), (std::vector<std::string>{"/run/user/1000/wayland-1"}));

    // nowhere for a relative one to be
    EXPECT_TRUE(displaySockets("wayland-1", "", "").empty());
}

TEST(Display, connections) {
    const std::vector<Proc::SUnixSocket> SOCKETS = {
        // what the compositor accepted, and what Xwayland did
        {.inode = 10, .path = "/run/user/1000/wayland-1", .peer = 20},
        {.inode = 11, .path = "/run/user/1000/wayland-1", .peer = 21},
        {.inode = 12, .path = "@/tmp/.X11-unix/X0", .peer = 22},

        // the clients' ends, and something else
        {.inode = 20, .path = "", .peer = 10},
        {.inode = 30, .path = "/run/dbus", .peer = 31},
    };

    const auto RESULT = displayConnections(SOCKETS, {"/run/user/1000/wayland-1", "@/tmp/.X11-unix/X0"});

    EXPECT_EQ(RESULT.servers, (std::unordered_set<uint64_t>{10, 11, 12}));
    EXPECT_EQ(RESULT.clients, (std::unordered_set<uint64_t>{20, 21, 22}));
}

TEST(Display, clientPids) {
    const SDisplayConnections CONNECTIONS = {.clients = {20, 21, 22}, .servers = {10, 12}};

    // 1 is the compositor, 2 is Xwayland, which is a client too. 3 and 4 are apps, 22 is gone
    const std::unordered_map<uint64_t, std::vector<int32_t>> HOLDERS = {
        {10, {1}},
        {12, {2}},
        {20, {3}},
        {21, {2, 4}},
    };

    EXPECT_EQ(clientPids(CONNECTIONS, HOLDERS), (std::unordered_set<int32_t>{3, 4}));
}
