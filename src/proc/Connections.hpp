#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    //NOLINTNEXTLINE
    enum eProtocol : uint8_t {
        PROTOCOL_TCP = 0,
        PROTOCOL_UDP,
    };

    // the kernel's, folded into what's worth telling apart
    //NOLINTNEXTLINE
    enum eConnectionState : uint8_t {
        // e.g. udp that's only bound
        CONNECTION_NONE = 0,
        CONNECTION_LISTENING,
        CONNECTION_ESTABLISHED,
        CONNECTION_CONNECTING,
        CONNECTION_CLOSING,
    };

    struct SConnection {
        eProtocol protocol = PROTOCOL_TCP;

        // e.g. "127.0.0.1:8080", "[::1]:53", or "*:68" on every address
        std::string local;

        // empty if it isn't connected
        std::string      remote;

        eConnectionState state = CONNECTION_NONE;
        uint64_t         inode = 0;
    };

    // every one in the contents of /proc/net/{tcp,udp}{,6}
    std::vector<SConnection> parseSocketTable(std::string_view table, eProtocol protocol, bool ipv6);

    // the tcp and udp ones it has open, in its own network namespace. Nothing if it can't be looked into, which is someone else's
    std::optional<std::vector<SConnection>> readConnections(int32_t pid);
}
