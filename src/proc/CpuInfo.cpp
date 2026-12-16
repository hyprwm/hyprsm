#include "CpuInfo.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include <algorithm>
#include <charconv>
#include <filesystem>
#include <map>
#include <set>
#include <utility>

constexpr std::string_view CPUS = "/sys/devices/system/cpu";

// the cpus in sysfs: cpu0, cpu1... but not cpufreq or cpuidle
static std::vector<std::filesystem::path> cpuDirectories() {
    std::vector<std::filesystem::path> result;
    std::error_code                    ec;

    for (const auto& entry : std::filesystem::directory_iterator(CPUS, ec)) {
        const auto NAME = entry.path().filename().native();
        if (NAME.starts_with("cpu") && Proc::number(std::string_view{NAME}.substr(3)))
            result.emplace_back(entry.path());
    }

    return result;
}

// trimmed, of a "key : value" line
static std::string_view value(std::string_view line) {
    const auto COLON = line.find(':');
    if (COLON == std::string_view::npos)
        return {};

    const auto VALUE = line.substr(COLON + 1);
    const auto START = VALUE.find_first_not_of(" \t");
    return START == std::string_view::npos ? std::string_view{} : VALUE.substr(START);
}

Proc::SCpuInfo Proc::parseCpuInfo(std::string_view cpuinfo) {
    SCpuInfo                                result;
    std::set<std::pair<uint64_t, uint64_t>> cores;
    uint64_t                                physicalId = 0;

    for (const auto& line : lines(cpuinfo)) {
        if (line.starts_with("processor"))
            ++result.threads;
        else if (line.starts_with("model name") && result.name.empty())
            result.name = value(line);
        else if (line.starts_with("physical id"))
            physicalId = number(value(line)).value_or(0);
        else if (line.starts_with("core id"))
            cores.emplace(physicalId, number(value(line)).value_or(0));
    }

    // some, e.g. in virtual machines, don't say
    result.cores = cores.empty() ? result.threads : cores.size();
    return result;
}

std::optional<uint64_t> Proc::parseCacheSize(std::string_view size) {
    uint64_t multiplier = 1;

    if (size.ends_with('K'))
        multiplier = 1024;
    else if (size.ends_with('M'))
        multiplier = 1024ULL * 1024;

    if (multiplier != 1)
        size.remove_suffix(1);

    const auto VALUE = number(size);
    if (!VALUE)
        return std::nullopt;

    return *VALUE * multiplier;
}

std::optional<double> Proc::parseUptime(std::string_view uptime) {
    const auto WORDS = words(uptime);
    if (WORDS.empty())
        return std::nullopt;

    double     result = 0;
    const auto END    = std::to_address(WORDS[0].end());

    const auto [ptr, ec] = std::from_chars(std::to_address(WORDS[0].begin()), END, result);
    if (ec != std::errc{} || ptr != END)
        return std::nullopt;

    return result;
}

// of all of the cores, by level. Cores share some, which are counted once
static std::vector<uint64_t> readCaches(const std::vector<std::filesystem::path>& cpus) {
    std::set<std::string>        seen;
    std::map<uint64_t, uint64_t> levels;
    std::error_code              ec;

    for (const auto& cpu : cpus) {
        for (const auto& entry : std::filesystem::directory_iterator(cpu / "cache", ec)) {
            if (!entry.path().filename().native().starts_with("index"))
                continue;

            const auto LEVEL  = Proc::readFile(entry.path() / "level");
            const auto TYPE   = Proc::readFile(entry.path() / "type");
            const auto SIZE   = Proc::readFile(entry.path() / "size");
            const auto SHARED = Proc::readFile(entry.path() / "shared_cpu_list");
            if (!LEVEL || !TYPE || !SIZE || !SHARED)
                continue;

            // one that's shared is in every one of the cpus that share it
            if (!seen.emplace(*LEVEL + *TYPE + *SHARED).second)
                continue;

            const auto LEVEL_NUMBER = Proc::number(Proc::words(*LEVEL).front());
            const auto BYTES        = Proc::parseCacheSize(Proc::words(*SIZE).front());
            if (LEVEL_NUMBER && BYTES)
                levels[*LEVEL_NUMBER] += *BYTES;
        }
    }

    std::vector<uint64_t> result;
    result.reserve(levels.size());

    for (const auto& [level, bytes] : levels) {
        result.emplace_back(bytes);
    }

    return result;
}

// in kHz, from a file in cpufreq
static std::optional<uint64_t> readFrequency(const std::filesystem::path& cpu, std::string_view file) {
    const auto CONTENTS = Proc::readFile(cpu / "cpufreq" / file);
    if (!CONTENTS)
        return std::nullopt;

    const auto WORDS = Proc::words(*CONTENTS);
    return WORDS.empty() ? std::nullopt : Proc::number(WORDS.front());
}

Proc::SCpuInfo Proc::readCpuInfo() {
    auto       result = parseCpuInfo(readFile("/proc/cpuinfo").value_or(""));
    const auto CPUS   = cpuDirectories();

    // the fastest one, some have cores that are slower
    for (const auto& cpu : CPUS) {
        result.maxSpeed = std::max(result.maxSpeed, readFrequency(cpu, "cpuinfo_max_freq").value_or(0));
    }

    result.caches = readCaches(CPUS);
    return result;
}

std::optional<uint64_t> Proc::readCpuSpeed() {
    uint64_t total = 0;
    size_t   count = 0;

    for (const auto& cpu : cpuDirectories()) {
        const auto SPEED = readFrequency(cpu, "scaling_cur_freq");
        if (!SPEED)
            continue;

        total += *SPEED;
        ++count;
    }

    if (count == 0)
        return std::nullopt;

    return total / count;
}

std::optional<double> Proc::readUptime() {
    return parseUptime(readFile("/proc/uptime").value_or(""));
}
