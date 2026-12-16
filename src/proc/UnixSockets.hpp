#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace Proc {
    struct SUnixSocket {
        uint64_t inode = 0;

        // of what it's bound to, or what accepted it was. Abstract ones start with '@'
        std::string path;

        // the inode of the other end
        uint64_t peer = 0;
    };

    // of the answers to a dump, they can take more than one read
    struct SUnixDiagChunk {
        std::vector<SUnixSocket> sockets;
        bool                     done = false;
    };

    // netlink messages from sock_diag, for a dump with UDIAG_SHOW_NAME and UDIAG_SHOW_PEER
    std::optional<SUnixDiagChunk> parseUnixDiag(std::span<const uint8_t> messages);

    // the connected ones, of every process
    std::optional<std::vector<SUnixSocket>> readUnixSockets();
}
