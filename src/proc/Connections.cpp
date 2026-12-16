#include "Connections.hpp"
#include "File.hpp"
#include "Parse.hpp"
#include "SocketHolders.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <filesystem>
#include <format>
#include <tuple>
#include <unordered_set>

#include <arpa/inet.h>
#include <netinet/in.h>

// of the lines, as in proc_net_tcp(5)
constexpr size_t LOCAL_WORD  = 1;
constexpr size_t REMOTE_WORD = 2;
constexpr size_t STATE_WORD  = 3;
constexpr size_t INODE_WORD  = 9;

// of an address, in hex: what's in a 32-bit word
constexpr size_t WORD_DIGITS = 8;

// from include/net/tcp_states.h
constexpr uint32_t TCP_ESTABLISHED = 0x01;
constexpr uint32_t TCP_SYN_SENT    = 0x02;
constexpr uint32_t TCP_SYN_RECV    = 0x03;
constexpr uint32_t TCP_LISTEN      = 0x0A;

// what an end that isn't there reads as: every address, and no port
constexpr std::string_view     NO_END = "*:0";

static std::optional<uint32_t> hex(std::string_view text) {
    uint32_t value       = 0;
    const auto [END, EC] = std::from_chars(text.data(), text.data() + text.size(), value, 16);

    if (EC != std::errc{} || END != text.data() + text.size())
        return std::nullopt;

    return value;
}

// e.g. "127.0.0.1:8080" for "0100007F:1F90", or "*:8080" on every address. It's printed by 32-bit words, each as it is in memory, so it's put back into memory like that
static std::optional<std::string> parseEndpoint(std::string_view text, bool ipv6) {
    const size_t WORDS = ipv6 ? 4 : 1;
    const auto   COLON = text.find(':');
    if (COLON != WORDS * WORD_DIGITS)
        return std::nullopt;

    std::array<uint32_t, 4> words = {};

    for (size_t i = 0; i < WORDS; ++i) {
        const auto WORD = hex(text.substr(i * WORD_DIGITS, WORD_DIGITS));
        if (!WORD)
            return std::nullopt;

        words[i] = *WORD;
    }

    const auto PORT = hex(text.substr(COLON + 1));
    if (!PORT || *PORT > UINT16_MAX)
        return std::nullopt;

    if (std::ranges::all_of(words, [](uint32_t word) { return word == 0; }))
        return std::format("*:{}", *PORT);

    std::array<char, INET6_ADDRSTRLEN> address = {};

    const auto                         V6      = std::bit_cast<in6_addr>(words);
    const auto                         V4      = std::bit_cast<in_addr>(words[0]);
    const auto                         WRITTEN = ipv6 ? inet_ntop(AF_INET6, &V6, address.data(), address.size()) : inet_ntop(AF_INET, &V4, address.data(), address.size());
    if (!WRITTEN)
        return std::nullopt;

    return ipv6 ? std::format("[{}]:{}", address.data(), *PORT) : std::format("{}:{}", address.data(), *PORT);
}

static Proc::eConnectionState tcpState(uint32_t state) {
    switch (state) {
        case TCP_ESTABLISHED: return Proc::CONNECTION_ESTABLISHED;
        case TCP_SYN_SENT:
        case TCP_SYN_RECV: return Proc::CONNECTION_CONNECTING;
        case TCP_LISTEN: return Proc::CONNECTION_LISTENING;
        default: return Proc::CONNECTION_CLOSING;
    }
}

std::vector<Proc::SConnection> Proc::parseSocketTable(std::string_view table, eProtocol protocol, bool ipv6) {
    std::vector<SConnection> result;

    // the first line is a header, which doesn't parse
    for (const auto& line : lines(table)) {
        const auto WORDS = words(line);
        if (WORDS.size() <= INODE_WORD)
            continue;

        const auto LOCAL  = parseEndpoint(WORDS[LOCAL_WORD], ipv6);
        const auto REMOTE = parseEndpoint(WORDS[REMOTE_WORD], ipv6);
        const auto STATE  = hex(WORDS[STATE_WORD]);
        const auto INODE  = number(WORDS[INODE_WORD]);
        if (!LOCAL || !REMOTE || !STATE || !INODE)
            continue;

        // nothing on the other end, e.g. a listening one
        const auto  CONNECTED = *REMOTE != NO_END;

        SConnection connection = {
            .protocol = protocol,
            .local    = *LOCAL,
            .remote   = CONNECTED ? *REMOTE : std::string{},
            .inode    = *INODE,
        };

        // udp has no connections, only ones that are bound to an end
        if (protocol == PROTOCOL_TCP)
            connection.state = tcpState(*STATE);
        else
            connection.state = CONNECTED ? CONNECTION_ESTABLISHED : CONNECTION_NONE;

        result.emplace_back(std::move(connection));
    }

    return result;
}

std::optional<std::vector<Proc::SConnection>> Proc::readConnections(int32_t pid) {
    const auto                   DIRECTORY = std::format("/proc/{}", pid);
    std::error_code              ec;
    std::unordered_set<uint64_t> inodes;

    // someone else's can't be looked into
    std::filesystem::directory_iterator fds{DIRECTORY + "/fd", ec};
    if (ec)
        return std::nullopt;

    for (const auto& fd : fds) {
        if (const auto INODE = parseSocketLink(std::filesystem::read_symlink(fd.path(), ec).native()); INODE)
            inodes.emplace(*INODE);
    }

    std::vector<SConnection> result;
    if (inodes.empty())
        return result;

    constexpr auto TABLES = std::to_array<std::tuple<std::string_view, eProtocol, bool>>({
        {"tcp", PROTOCOL_TCP, false},
        {"tcp6", PROTOCOL_TCP, true},
        {"udp", PROTOCOL_UDP, false},
        {"udp6", PROTOCOL_UDP, true},
    });

    // its own namespace's, e.g. a container's
    for (const auto& [name, protocol, ipv6] : TABLES) {
        for (auto& connection : parseSocketTable(readFile(std::format("{}/net/{}", DIRECTORY, name)).value_or(""), protocol, ipv6)) {
            if (inodes.contains(connection.inode))
                result.emplace_back(std::move(connection));
        }
    }

    return result;
}
