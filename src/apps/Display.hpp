#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace Proc {
    struct SUnixSocket;
}

namespace Apps {
    // where clients connect to the display: wayland's socket, and X11's as a file and as an abstract one. From $WAYLAND_DISPLAY, $XDG_RUNTIME_DIR and $DISPLAY
    std::vector<std::string> displaySockets(std::string_view waylandDisplay, std::string_view runtimeDir, std::string_view xDisplay);

    struct SDisplayConnections {
        // the ends the clients have
        std::unordered_set<uint64_t> clients;

        // the ones the display servers accepted, e.g. the compositor or Xwayland
        std::unordered_set<uint64_t> servers;

        bool                         operator==(const SDisplayConnections&) const = default;
    };

    SDisplayConnections displayConnections(const std::vector<Proc::SUnixSocket>& sockets, const std::vector<std::string>& paths);

    // the ones holding the clients' ends, besides servers: Xwayland is a client of the compositor too
    std::unordered_set<int32_t> clientPids(const SDisplayConnections& connections, const std::unordered_map<uint64_t, std::vector<int32_t>>& holders);
}
