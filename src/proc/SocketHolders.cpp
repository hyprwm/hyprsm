#include "SocketHolders.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <filesystem>
#include <format>

constexpr std::string_view SOCKET_PREFIX = "socket:[";

std::optional<uint64_t>    Proc::parseSocketLink(std::string_view link) {
    if (!link.starts_with(SOCKET_PREFIX) || !link.ends_with(']'))
        return std::nullopt;

    return number(link.substr(SOCKET_PREFIX.size(), link.size() - SOCKET_PREFIX.size() - 1));
}

std::unordered_map<uint64_t, std::vector<int32_t>> Proc::socketHolders(const std::unordered_set<uint64_t>& inodes) {
    std::unordered_map<uint64_t, std::vector<int32_t>> result;
    std::error_code                                    ec;

    if (inodes.empty())
        return result;

    for (const auto& process : std::filesystem::directory_iterator("/proc", ec)) {
        const auto PID = number(process.path().filename().native());
        if (!PID)
            continue;

        // someone else's can't be read, and some are gone by now
        for (const auto& fd : std::filesystem::directory_iterator(process.path() / "fd", ec)) {
            const auto INODE = parseSocketLink(std::filesystem::read_symlink(fd.path(), ec).native());
            if (!INODE || !inodes.contains(*INODE))
                continue;

            auto& holders = result[*INODE];

            // a process can have it open more than once
            if (holders.empty() || holders.back() != sc<int32_t>(*PID))
                holders.emplace_back(sc<int32_t>(*PID));
        }
    }

    return result;
}
