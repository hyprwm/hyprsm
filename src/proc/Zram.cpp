#include "Zram.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include <filesystem>

constexpr std::string_view BLOCK = "/sys/block";

// of mm_stat, as in the kernel's zram docs
constexpr size_t           ORIGINAL_WORD   = 0;
constexpr size_t           COMPRESSED_WORD = 1;
constexpr size_t           USED_WORD       = 2;

std::optional<Proc::SZram> Proc::parseZramStat(std::string_view mmStat) {
    const auto WORDS = words(mmStat);
    if (WORDS.size() <= USED_WORD)
        return std::nullopt;

    const auto ORIGINAL   = number(WORDS[ORIGINAL_WORD]);
    const auto COMPRESSED = number(WORDS[COMPRESSED_WORD]);
    const auto USED       = number(WORDS[USED_WORD]);
    if (!ORIGINAL || !COMPRESSED || !USED)
        return std::nullopt;

    return SZram{.original = *ORIGINAL, .compressed = *COMPRESSED, .used = *USED};
}

std::optional<Proc::SZram> Proc::readZram() {
    std::optional<SZram> result;
    std::error_code      ec;

    for (const auto& entry : std::filesystem::directory_iterator(BLOCK, ec)) {
        if (!entry.path().filename().native().starts_with("zram"))
            continue;

        const auto STAT = parseZramStat(readFile(entry.path() / "mm_stat").value_or(""));
        if (!STAT)
            continue;

        if (!result)
            result.emplace();

        auto& sum = *result;
        sum.original += STAT->original;
        sum.compressed += STAT->compressed;
        sum.used += STAT->used;
    }

    return result;
}
