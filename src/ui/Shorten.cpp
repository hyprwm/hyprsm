#include "Shorten.hpp"

#include "../helpers/Memory.hpp"

#include <cstdint>

#include <hyprutils/string/String.hpp>

// of a character in UTF-8
static bool isStart(char c) {
    return (sc<uint8_t>(c) & 0xC0) != 0x80;
}

// newlines, tabs and the like
static bool isControl(char c) {
    return sc<uint8_t>(c) < 0x20 || c == 0x7F;
}

std::string UI::shorten(std::string_view text, size_t maxLength) {
    std::string result;
    size_t      length = 0;

    result.reserve(text.size());

    for (const char c : text) {
        if (isStart(c) && ++length > maxLength)
            return std::string{Hyprutils::String::trim(result)} + "…";

        result += isControl(c) ? ' ' : c;
    }

    return result;
}
