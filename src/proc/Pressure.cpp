#include "Pressure.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include <charconv>
#include <format>
#include <memory>

// e.g. 3.1 for "avg10=3.10", in percent
static std::optional<double> average(std::string_view line) {
    constexpr std::string_view KEY = "avg10=";

    for (const auto& word : Proc::words(line)) {
        if (!word.starts_with(KEY))
            continue;

        double     value = 0;
        const auto TEXT  = word.substr(KEY.size());
        const auto END   = std::to_address(TEXT.end());

        const auto [ptr, ec] = std::from_chars(std::to_address(TEXT.begin()), END, value);
        if (ec != std::errc{} || ptr != END)
            return std::nullopt;

        return value;
    }

    return std::nullopt;
}

std::optional<Proc::SPressure> Proc::parsePressure(std::string_view pressure) {
    std::optional<double> some;
    std::optional<double> full;

    for (const auto& line : lines(pressure)) {
        if (line.starts_with("some "))
            some = average(line);
        else if (line.starts_with("full "))
            full = average(line);
    }

    if (!some)
        return std::nullopt;

    // the kernel has a full line for the cpu too, it's always 0 there
    return SPressure{.some = *some / 100, .full = full ? std::optional{*full / 100} : std::nullopt};
}

std::optional<Proc::SPressure> Proc::readPressure(std::string_view resource) {
    const auto CONTENTS = readFile(std::format("/proc/pressure/{}", resource));
    if (!CONTENTS)
        return std::nullopt;

    return parsePressure(*CONTENTS);
}
