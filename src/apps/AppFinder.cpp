#include "AppFinder.hpp"

#include "../proc/SocketHolders.hpp"
#include "../proc/UnixSockets.hpp"

#include <cstdlib>

// nothing if it's not set
static std::string_view environment(const char* name) {
    const auto* VALUE = std::getenv(name);
    return VALUE ? VALUE : "";
}

CAppFinder::CAppFinder() : m_paths(Apps::displaySockets(environment("WAYLAND_DISPLAY"), environment("XDG_RUNTIME_DIR"), environment("DISPLAY"))) {
    ;
}

const std::unordered_set<int32_t>& CAppFinder::find() {
    const auto SOCKETS = Proc::readUnixSockets();
    if (!SOCKETS)
        return m_pids;

    auto connections = Apps::displayConnections(*SOCKETS, m_paths);
    if (connections == m_connections)
        return m_pids;

    m_connections = std::move(connections);

    std::unordered_set<uint64_t> inodes = m_connections.clients;
    inodes.insert(m_connections.servers.begin(), m_connections.servers.end());

    m_pids = Apps::clientPids(m_connections, Proc::socketHolders(inodes));
    return m_pids;
}
