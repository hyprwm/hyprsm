#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace Proc {
    // e.g. 123 for "socket:[123]", what a socket's fd links to
    std::optional<uint64_t> parseSocketLink(std::string_view link);

    // by inode, the processes that have them open. Only the ones that can be looked into, which is ours
    std::unordered_map<uint64_t, std::vector<int32_t>> socketHolders(const std::unordered_set<uint64_t>& inodes);
}
