#include "Process.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <filesystem>
#include <format>

constexpr uint64_t KIB = 1024;

// after the name, counting from the state, which is the 3rd field in proc(5)
constexpr size_t UTIME_WORD = 14 - 3;
constexpr size_t STIME_WORD = 15 - 3;

// in "Uid:" there's the real one, then the effective one
constexpr size_t                  EFFECTIVE_UID_WORD = 2;

std::optional<Proc::SProcessStat> Proc::parseProcessStat(std::string_view stat) {
    // e.g. "1234 (a (b) c) S 1 ...", the name can have anything in it
    const auto OPEN  = stat.find('(');
    const auto CLOSE = stat.rfind(')');
    if (OPEN == std::string_view::npos || CLOSE == std::string_view::npos || CLOSE < OPEN)
        return std::nullopt;

    const auto WORDS = words(stat.substr(CLOSE + 1));
    if (WORDS.size() <= STIME_WORD)
        return std::nullopt;

    const auto UTIME = number(WORDS[UTIME_WORD]);
    const auto STIME = number(WORDS[STIME_WORD]);
    if (!UTIME || !STIME)
        return std::nullopt;

    return SProcessStat{
        .name    = std::string{stat.substr(OPEN + 1, CLOSE - OPEN - 1)},
        .cpuTime = *UTIME + *STIME,
    };
}

std::optional<Proc::SProcessStatus> Proc::parseProcessStatus(std::string_view status) {
    std::optional<uint32_t> uid;
    uint64_t                memory = 0;

    for (const auto& line : lines(status)) {
        const auto WORDS = words(line);
        if (WORDS.empty())
            continue;

        // e.g. "Uid:	1000	1000	1000	1000"
        if (WORDS[0] == "Uid:" && WORDS.size() > EFFECTIVE_UID_WORD) {
            if (const auto VALUE = number(WORDS[EFFECTIVE_UID_WORD]); VALUE)
                uid = sc<uint32_t>(*VALUE);
        }

        // e.g. "VmRSS:	   12345 kB"
        if (WORDS[0] == "VmRSS:" && WORDS.size() > 1)
            memory = number(WORDS[1]).value_or(0) * KIB;
    }

    if (!uid)
        return std::nullopt;

    return SProcessStatus{.uid = *uid, .memory = memory};
}

static std::optional<Proc::SProcess> readProcess(int32_t pid) {
    const auto STAT   = Proc::readFile(std::format("/proc/{}/stat", pid));
    const auto STATUS = Proc::readFile(std::format("/proc/{}/status", pid));
    if (!STAT || !STATUS)
        return std::nullopt;

    const auto PARSED_STAT   = Proc::parseProcessStat(*STAT);
    const auto PARSED_STATUS = Proc::parseProcessStatus(*STATUS);
    if (!PARSED_STAT || !PARSED_STATUS)
        return std::nullopt;

    return Proc::SProcess{
        .pid     = pid,
        .name    = PARSED_STAT->name,
        .uid     = PARSED_STATUS->uid,
        .cpuTime = PARSED_STAT->cpuTime,
        .memory  = PARSED_STATUS->memory,
    };
}

std::vector<Proc::SProcess> Proc::readProcesses() {
    std::vector<SProcess> result;
    std::error_code       ec;

    // threads aren't in /proc itself, only in /proc/<pid>/task
    for (const auto& entry : std::filesystem::directory_iterator("/proc", ec)) {
        const auto PID = number(entry.path().filename().native());
        if (!PID)
            continue;

        if (auto process = readProcess(sc<int32_t>(*PID)); process)
            result.emplace_back(std::move(*process));
    }

    return result;
}
