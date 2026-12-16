#include "Cpu.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

// user nice system idle iowait irq softirq steal. The guest times after them are in user and nice already
constexpr size_t COUNTED_FIELDS = 8;
constexpr size_t IDLE_FIELD     = 3;
constexpr size_t IOWAIT_FIELD   = 4;

// e.g. "cpu0 100 20 30 400 50 6 7 8 9 10", old kernels have fewer
static std::optional<Proc::SCpuTimes> parseCpuLine(const std::vector<std::string_view>& words) {
    // there's no idle without the first four, after the name
    if (words.size() < IDLE_FIELD + 2)
        return std::nullopt;

    Proc::SCpuTimes times;
    uint64_t        idle = 0;

    for (size_t field = 0; field < COUNTED_FIELDS && field + 1 < words.size(); ++field) {
        const auto VALUE = Proc::number(words[field + 1]);
        if (!VALUE)
            return std::nullopt;

        times.total += *VALUE;

        if (field == IDLE_FIELD || field == IOWAIT_FIELD)
            idle += *VALUE;
    }

    times.busy = times.total - idle;
    return times;
}

std::optional<Proc::SCpuStat> Proc::parseCpuStat(std::string_view stat) {
    std::optional<SCpuStat> result;

    for (const auto& line : lines(stat)) {
        const auto WORDS = words(line);
        if (WORDS.empty() || !WORDS.front().starts_with("cpu"))
            continue;

        const auto TIMES = parseCpuLine(WORDS);
        if (!TIMES)
            return std::nullopt;

        if (!result)
            result = SCpuStat{};

        if (WORDS.front() == "cpu")
            result->all = *TIMES;
        else
            result->cores.emplace_back(*TIMES);
    }

    return result;
}

std::optional<Proc::SCpuStat> Proc::readCpuStat() {
    const auto STAT = readFile("/proc/stat");
    if (!STAT)
        return std::nullopt;

    return parseCpuStat(*STAT);
}

double Proc::cpuUsage(const SCpuTimes& before, const SCpuTimes& after) {
    // iowait can go backwards, so busy can too
    if (after.total <= before.total || after.busy < before.busy)
        return 0;

    return std::clamp(sc<double>(after.busy - before.busy) / sc<double>(after.total - before.total), 0.0, 1.0);
}
