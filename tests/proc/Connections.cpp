#include "proc/Connections.hpp"
#include "helpers/Memory.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace Proc;

// the addresses are as they're in memory, so these are of little endian machines
constexpr std::string_view TCP = "  sl  local_address rem_address   st tx_queue rx_queue tr tm->when retrnsmt   uid  timeout inode\n"
                                 "   0: 0100007F:1F90 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 1699139 1 0000000000000000 100 0 0 10 0\n"
                                 "   1: 0501A8C0:C822 04705A8C:01BB 01 00000000:00000000 02:000A7D5A 00000000  1000        0 1554203 1 0000000000000000 20 4 30 10 -1\n"
                                 "   2: 0501A8C0:C824 04705A8C:01BB 02 00000000:00000000 02:000A7D5A 00000000  1000        0 1554204 1 0000000000000000 20 4 30 10 -1\n"
                                 "   3: 0501A8C0:C826 04705A8C:01BB 06 00000000:00000000 02:000A7D5A 00000000  1000        0 0 1 0000000000000000 20 4 30 10 -1\n";

TEST(Connections, tcp) {
    const auto RESULT = parseSocketTable(TCP, PROTOCOL_TCP, false);
    ASSERT_EQ(RESULT.size(), 4);

    EXPECT_EQ(RESULT[0].local, "127.0.0.1:8080");
    EXPECT_EQ(RESULT[0].remote, "");
    EXPECT_EQ(RESULT[0].state, CONNECTION_LISTENING);
    EXPECT_EQ(RESULT[0].inode, 1699139);

    EXPECT_EQ(RESULT[1].local, "192.168.1.5:51234");
    EXPECT_EQ(RESULT[1].remote, "140.90.112.4:443");
    EXPECT_EQ(RESULT[1].state, CONNECTION_ESTABLISHED);
    EXPECT_EQ(RESULT[1].protocol, PROTOCOL_TCP);

    EXPECT_EQ(RESULT[2].state, CONNECTION_CONNECTING);
    EXPECT_EQ(RESULT[3].state, CONNECTION_CLOSING);
}

TEST(Connections, udp6) {
    const auto RESULT = parseSocketTable(
        "  sl  local_address                         remote_address                        st tx_queue rx_queue tr tm->when retrnsmt   uid  timeout inode ref pointer drops\n"
        " 1: 00000000000000000000000001000000:0035 00000000000000000000000000000000:0000 07 00000000:00000000 00:00000000 00000000   0        0 41 2 0000000000000000 0\n"
        " 2: 00000000000000000000000000000000:14E9 00000000000000000000000000000000:0000 07 00000000:00000000 00:00000000 00000000   0        0 42 2 0000000000000000 0\n"
        " 3: 00000000000000000000000001000000:9C40 00000000000000000000000001000000:0035 01 00000000:00000000 00:00000000 00000000   0        0 43 2 0000000000000000 0\n",
        PROTOCOL_UDP, true);
    ASSERT_EQ(RESULT.size(), 3);

    EXPECT_EQ(RESULT[0].local, "[::1]:53");
    EXPECT_EQ(RESULT[0].state, CONNECTION_NONE);

    // on every address
    EXPECT_EQ(RESULT[1].local, "*:5353");

    EXPECT_EQ(RESULT[2].remote, "[::1]:53");
    EXPECT_EQ(RESULT[2].state, CONNECTION_ESTABLISHED);
    EXPECT_EQ(RESULT[2].protocol, PROTOCOL_UDP);
}

TEST(Connections, broken) {
    EXPECT_TRUE(parseSocketTable("", PROTOCOL_TCP, false).empty());

    // too short, not hex, and of the wrong family
    EXPECT_TRUE(parseSocketTable("   0: 0100007F:1F90 00000000:0000 0A\n", PROTOCOL_TCP, false).empty());
    EXPECT_TRUE(parseSocketTable("   0: 0100007G:1F90 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 1\n", PROTOCOL_TCP, false).empty());
    EXPECT_TRUE(parseSocketTable("   0: 0100007F:1F90 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 1\n", PROTOCOL_TCP, true).empty());
}

TEST(Connections, findsItsOwn) {
    // one that listens, on whatever port is free
    const auto SOCKET = socket(AF_INET, SOCK_STREAM, 0);
    ASSERT_GE(SOCKET, 0);

    sockaddr_in address = {};
    address.sin_family  = AF_INET;
    address.sin_addr    = {htonl(INADDR_LOOPBACK)};

    ASSERT_EQ(bind(SOCKET, rc<sockaddr*>(&address), sizeof(address)), 0);
    ASSERT_EQ(listen(SOCKET, 1), 0);

    const auto RESULT = readConnections(std::stoi(std::filesystem::read_symlink("/proc/self").string()));
    close(SOCKET);

    ASSERT_TRUE(RESULT);
    EXPECT_TRUE(std::ranges::any_of(*RESULT, [](const auto& connection) { return connection.state == CONNECTION_LISTENING && connection.local.starts_with("127.0.0.1:"); }));
}
