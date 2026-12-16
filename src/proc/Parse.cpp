#include "Parse.hpp"

#include <charconv>
#include <memory>

static std::vector<std::string_view> split(std::string_view text, std::string_view separators) {
    std::vector<std::string_view> result;

    while (!text.empty()) {
        const auto START = text.find_first_not_of(separators);
        if (START == std::string_view::npos)
            break;

        text           = text.substr(START);
        const auto END = text.find_first_of(separators);

        result.emplace_back(text.substr(0, END));

        if (END == std::string_view::npos)
            break;

        text = text.substr(END);
    }

    return result;
}

std::vector<std::string_view> Proc::words(std::string_view text) {
    return split(text, " \t\n");
}

std::vector<std::string_view> Proc::lines(std::string_view text) {
    return split(text, "\n");
}

std::optional<uint64_t> Proc::number(std::string_view text) {
    uint64_t   value = 0;
    const auto BEGIN = std::to_address(text.begin());
    const auto END   = std::to_address(text.end());

    const auto [ptr, ec] = std::from_chars(BEGIN, END, value);
    if (ec != std::errc{} || ptr != END)
        return std::nullopt;

    return value;
}

std::optional<int64_t> Proc::signedNumber(std::string_view text) {
    int64_t    value = 0;
    const auto BEGIN = std::to_address(text.begin());
    const auto END   = std::to_address(text.end());

    const auto [ptr, ec] = std::from_chars(BEGIN, END, value);
    if (ec != std::errc{} || ptr != END)
        return std::nullopt;

    return value;
}
