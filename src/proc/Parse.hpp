#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

namespace Proc {
    // split on spaces, tabs and newlines, without empty ones
    std::vector<std::string_view> words(std::string_view text);

    // split on newlines, without empty ones
    std::vector<std::string_view> lines(std::string_view text);

    // all of it has to be the number
    std::optional<uint64_t> number(std::string_view text);
    std::optional<int64_t>  signedNumber(std::string_view text);
}
