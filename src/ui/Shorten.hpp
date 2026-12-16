#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace UI {
    // on one line, cut off if it's longer than maxLength characters
    std::string shorten(std::string_view text, size_t maxLength);
}
