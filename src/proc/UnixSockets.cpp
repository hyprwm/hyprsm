#include "UnixSockets.hpp"

#include "../helpers/Logger.hpp"

#include <cstring>

#include <hyprutils/os/FileDescriptor.hpp>

#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <linux/sock_diag.h>
#include <linux/unix_diag.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

using namespace Hyprutils::OS;

// a page or two of answers at once
constexpr size_t BUFFER_SIZE = 32768;

// netlink's structs aren't aligned to anything in what's read
template <typename T>
static T read(std::span<const uint8_t> data) {
    T value = {};
    std::memcpy(&value, data.data(), sizeof(T));
    return value;
}

static std::string name(std::span<const uint8_t> value) {
    std::string result{value.begin(), value.end()};

    if (!result.empty() && result.front() == '\0')
        result.front() = '@';
    else if (const auto END = result.find('\0'); END != std::string::npos)
        result.resize(END);

    return result;
}

static Proc::SUnixSocket parseSocket(std::span<const uint8_t> payload) {
    const auto        MESSAGE = read<unix_diag_msg>(payload);
    Proc::SUnixSocket socket  = {.inode = MESSAGE.udiag_ino};

    // attributes, after the message
    for (size_t offset = NLMSG_ALIGN(sizeof(unix_diag_msg)); offset + sizeof(rtattr) <= payload.size();) {
        const auto ATTRIBUTE = read<rtattr>(payload.subspan(offset));
        if (ATTRIBUTE.rta_len < sizeof(rtattr) || offset + ATTRIBUTE.rta_len > payload.size())
            break;

        const auto VALUE = payload.subspan(offset + RTA_LENGTH(0), ATTRIBUTE.rta_len - RTA_LENGTH(0));

        if (ATTRIBUTE.rta_type == UNIX_DIAG_NAME)
            socket.path = name(VALUE);
        else if (ATTRIBUTE.rta_type == UNIX_DIAG_PEER && VALUE.size() >= sizeof(uint32_t))
            socket.peer = read<uint32_t>(VALUE);

        offset += RTA_ALIGN(ATTRIBUTE.rta_len);
    }

    return socket;
}

std::optional<Proc::SUnixDiagChunk> Proc::parseUnixDiag(std::span<const uint8_t> messages) {
    SUnixDiagChunk chunk;

    for (size_t offset = 0; offset + sizeof(nlmsghdr) <= messages.size();) {
        const auto HEADER = read<nlmsghdr>(messages.subspan(offset));
        if (HEADER.nlmsg_len < NLMSG_HDRLEN || offset + HEADER.nlmsg_len > messages.size())
            return std::nullopt;

        if (HEADER.nlmsg_type == NLMSG_ERROR)
            return std::nullopt;

        if (HEADER.nlmsg_type == NLMSG_DONE) {
            chunk.done = true;
            return chunk;
        }

        const auto PAYLOAD = messages.subspan(offset + NLMSG_HDRLEN, HEADER.nlmsg_len - NLMSG_HDRLEN);
        if (HEADER.nlmsg_type == SOCK_DIAG_BY_FAMILY && PAYLOAD.size() >= sizeof(unix_diag_msg))
            chunk.sockets.emplace_back(parseSocket(PAYLOAD));

        offset += NLMSG_ALIGN(HEADER.nlmsg_len);
    }

    return chunk;
}

std::optional<std::vector<Proc::SUnixSocket>> Proc::readUnixSockets() {
    CFileDescriptor fd{socket(AF_NETLINK, SOCK_DGRAM | SOCK_CLOEXEC, NETLINK_SOCK_DIAG)};
    if (!fd.isValid())
        return std::nullopt;

    struct {
        nlmsghdr      header;
        unix_diag_req request;
    } message = {
        .header =
            {
                .nlmsg_len   = sizeof(message),
                .nlmsg_type  = SOCK_DIAG_BY_FAMILY,
                .nlmsg_flags = NLM_F_REQUEST | NLM_F_DUMP,
            },
        .request =
            {
                .sdiag_family = AF_UNIX,
                .udiag_states = 1 << TCP_ESTABLISHED,
                .udiag_show   = UDIAG_SHOW_NAME | UDIAG_SHOW_PEER,
            },
    };

    if (send(fd.get(), &message, sizeof(message), 0) != sizeof(message)) {
        g_logger->log(LOG_WARN, "Couldn't ask for the unix sockets");
        return std::nullopt;
    }

    std::vector<SUnixSocket> result;
    std::vector<uint8_t>     buffer(BUFFER_SIZE);

    while (true) {
        const auto READ = recv(fd.get(), buffer.data(), buffer.size(), 0);
        if (READ <= 0)
            return std::nullopt;

        auto chunk = parseUnixDiag({buffer.data(), sc<size_t>(READ)});
        if (!chunk)
            return std::nullopt;

        result.insert(result.end(), chunk->sockets.begin(), chunk->sockets.end());

        if (chunk->done)
            return result;
    }
}
