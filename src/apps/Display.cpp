#include "Display.hpp"

#include "../proc/Parse.hpp"
#include "../proc/UnixSockets.hpp"

#include <algorithm>
#include <format>

std::vector<std::string> Apps::displaySockets(std::string_view waylandDisplay, std::string_view runtimeDir, std::string_view xDisplay) {
    std::vector<std::string> result;

    // the default, with nothing set
    if (waylandDisplay.empty())
        waylandDisplay = "wayland-0";

    if (waylandDisplay.starts_with('/'))
        result.emplace_back(waylandDisplay);
    else if (!runtimeDir.empty())
        result.emplace_back(std::format("{}/{}", runtimeDir, waylandDisplay));

    // e.g. ":0" or ":0.0", anything with a host before the ':' isn't local
    const auto COLON = xDisplay.find(':');
    if (COLON != 0)
        return result;

    const auto NUMBER = Proc::number(xDisplay.substr(1, xDisplay.find('.') - 1));
    if (!NUMBER)
        return result;

    result.emplace_back(std::format("/tmp/.X11-unix/X{}", *NUMBER));
    result.emplace_back(std::format("@/tmp/.X11-unix/X{}", *NUMBER));
    return result;
}

Apps::SDisplayConnections Apps::displayConnections(const std::vector<Proc::SUnixSocket>& sockets, const std::vector<std::string>& paths) {
    SDisplayConnections result;

    // what a server accepted is named after where it listens, clients' ends aren't named
    for (const auto& socket : sockets) {
        if (socket.peer == 0 || !std::ranges::contains(paths, socket.path))
            continue;

        result.servers.emplace(socket.inode);
        result.clients.emplace(socket.peer);
    }

    return result;
}

std::unordered_set<int32_t> Apps::clientPids(const SDisplayConnections& connections, const std::unordered_map<uint64_t, std::vector<int32_t>>& holders) {
    std::unordered_set<int32_t> servers;
    std::unordered_set<int32_t> result;

    for (const auto INODE : connections.servers) {
        if (const auto IT = holders.find(INODE); IT != holders.end())
            servers.insert(IT->second.begin(), IT->second.end());
    }

    for (const auto INODE : connections.clients) {
        const auto IT = holders.find(INODE);
        if (IT == holders.end())
            continue;

        for (const auto PID : IT->second) {
            if (!servers.contains(PID))
                result.emplace(PID);
        }
    }

    return result;
}
