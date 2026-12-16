#include "MemInfo.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include <unordered_map>

constexpr uint64_t            KIB = 1024;

std::optional<Proc::SMemInfo> Proc::parseMemInfo(std::string_view meminfo) {
    std::unordered_map<std::string_view, uint64_t> fields;

    // e.g. "MemTotal:       16303428 kB", the few without "kB" are counts
    for (const auto& line : lines(meminfo)) {
        const auto WORDS = words(line);
        if (WORDS.size() < 2 || !WORDS[0].ends_with(':'))
            continue;

        const auto VALUE = number(WORDS[1]);
        if (!VALUE)
            continue;

        const auto UNIT                                 = WORDS.size() > 2 && WORDS[2] == "kB" ? KIB : 1;
        fields[WORDS[0].substr(0, WORDS[0].size() - 1)] = *VALUE * UNIT;
    }

    if (!fields.contains("MemTotal") || !fields.contains("MemAvailable"))
        return std::nullopt;

    // without swap, there's none of it
    return SMemInfo{
        .total     = fields["MemTotal"],
        .available = fields["MemAvailable"],
        .swapTotal = fields["SwapTotal"],
        .swapFree  = fields["SwapFree"],
    };
}

std::optional<Proc::SMemInfo> Proc::readMemInfo() {
    const auto MEMINFO = readFile("/proc/meminfo");
    if (!MEMINFO)
        return std::nullopt;

    return parseMemInfo(*MEMINFO);
}
