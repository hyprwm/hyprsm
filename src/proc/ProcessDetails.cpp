#include "ProcessDetails.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <filesystem>
#include <format>
#include <iterator>
#include <unordered_map>

#include <unistd.h>

constexpr uint64_t KIB = 1024;

// after the name, counting from the state, which is the 3rd field in proc(5)
constexpr size_t STATE_WORD      = 0;
constexpr size_t PPID_WORD       = 4 - 3;
constexpr size_t UTIME_WORD      = 14 - 3;
constexpr size_t STIME_WORD      = 15 - 3;
constexpr size_t PRIORITY_WORD   = 18 - 3;
constexpr size_t NICE_WORD       = 19 - 3;
constexpr size_t THREADS_WORD    = 20 - 3;
constexpr size_t START_TIME_WORD = 22 - 3;
constexpr size_t POLICY_WORD     = 41 - 3;

// "Key: value" lines, e.g. "RssAnon:	     744 kB"
static std::unordered_map<std::string_view, uint64_t> fields(std::string_view text) {
    std::unordered_map<std::string_view, uint64_t> result;

    for (const auto& line : Proc::lines(text)) {
        const auto WORDS = Proc::words(line);
        if (WORDS.size() < 2 || !WORDS[0].ends_with(':'))
            continue;

        const auto VALUE = Proc::number(WORDS[1]);
        if (!VALUE)
            continue;

        const auto UNIT                                 = WORDS.size() > 2 && WORDS[2] == "kB" ? KIB : 1;
        result[WORDS[0].substr(0, WORDS[0].size() - 1)] = *VALUE * UNIT;
    }

    return result;
}

std::optional<Proc::SProcessScheduling> Proc::parseScheduling(std::string_view stat) {
    // the name can have anything in it
    const auto CLOSE = stat.rfind(')');
    if (CLOSE == std::string_view::npos)
        return std::nullopt;

    const auto WORDS = words(stat.substr(CLOSE + 1));
    if (WORDS.size() <= POLICY_WORD || WORDS[STATE_WORD].empty())
        return std::nullopt;

    const auto PPID     = number(WORDS[PPID_WORD]);
    const auto UTIME    = number(WORDS[UTIME_WORD]);
    const auto STIME    = number(WORDS[STIME_WORD]);
    const auto PRIORITY = signedNumber(WORDS[PRIORITY_WORD]);
    const auto NICE     = signedNumber(WORDS[NICE_WORD]);
    const auto THREADS  = number(WORDS[THREADS_WORD]);
    const auto START    = number(WORDS[START_TIME_WORD]);
    const auto POLICY   = number(WORDS[POLICY_WORD]);
    if (!PPID || !UTIME || !STIME || !PRIORITY || !NICE || !THREADS || !START || !POLICY)
        return std::nullopt;

    return SProcessScheduling{
        .state     = WORDS[STATE_WORD].front(),
        .parent    = sc<int32_t>(*PPID),
        .priority  = *PRIORITY,
        .nice      = *NICE,
        .threads   = sc<uint32_t>(*THREADS),
        .policy    = sc<uint32_t>(*POLICY),
        .cpuTime   = *UTIME + *STIME,
        .startTime = *START,
    };
}

Proc::SProcessMemory Proc::parseProcessMemory(std::string_view status) {
    auto values = fields(status);

    // kernel threads have none of it
    return SProcessMemory{
        .residentAnonymous   = values["RssAnon"],
        .residentFile        = values["RssFile"],
        .residentShared      = values["RssShmem"],
        .swap                = values["VmSwap"],
        .virtualSize         = values["VmSize"],
        .peakResident        = values["VmHWM"],
        .voluntarySwitches   = values["voluntary_ctxt_switches"],
        .involuntarySwitches = values["nonvoluntary_ctxt_switches"],
    };
}

std::optional<Proc::SProcessIo> Proc::parseProcessIo(std::string_view io) {
    auto values = fields(io);
    if (!values.contains("read_bytes") || !values.contains("write_bytes"))
        return std::nullopt;

    return SProcessIo{.read = values["read_bytes"], .written = values["write_bytes"]};
}

std::string Proc::parseCommandLine(std::string_view cmdline) {
    while (cmdline.ends_with('\0')) {
        cmdline.remove_suffix(1);
    }

    std::string result{cmdline};
    std::ranges::replace(result, '\0', ' ');
    return result;
}

double Proc::jiffiesToSeconds(uint64_t jiffies) {
    // how many a second there are doesn't change
    static const auto TICKS = sysconf(_SC_CLK_TCK);

    return TICKS > 0 ? sc<double>(jiffies) / sc<double>(TICKS) : 0;
}

std::optional<Proc::SProcessDetails> Proc::readProcessDetails(int32_t pid) {
    const auto DIRECTORY  = std::format("/proc/{}", pid);
    const auto SCHEDULING = parseScheduling(readFile(DIRECTORY + "/stat").value_or(""));
    if (!SCHEDULING)
        return std::nullopt;

    SProcessDetails details = {
        .scheduling  = *SCHEDULING,
        .memory      = parseProcessMemory(readFile(DIRECTORY + "/status").value_or("")),
        .io          = parseProcessIo(readFile(DIRECTORY + "/io").value_or("")),
        .commandLine = parseCommandLine(readFile(DIRECTORY + "/cmdline").value_or("")),
    };

    const auto CGROUP = readCgroupPath(pid);
    details.unit      = cgroupUnit(CGROUP);
    details.container = cgroupContainer(CGROUP);

    details.connections = readConnections(pid);

    if (const auto SCORE = readFile(DIRECTORY + "/oom_score"); SCORE && !words(*SCORE).empty())
        details.oomScore = signedNumber(words(*SCORE).front());

    // someone else's can't be looked into
    std::error_code ec;

    details.executable       = std::filesystem::read_symlink(DIRECTORY + "/exe", ec).string();
    details.workingDirectory = std::filesystem::read_symlink(DIRECTORY + "/cwd", ec).string();

    if (std::filesystem::directory_iterator files{DIRECTORY + "/fd", ec}; !ec)
        details.openFiles = std::distance(files, std::filesystem::directory_iterator{});

    return details;
}
