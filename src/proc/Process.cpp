#include "Process.hpp"
#include "Cgroup.hpp"
#include "File.hpp"
#include "Parse.hpp"
#include "ProcessDetails.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <filesystem>
#include <format>

constexpr uint64_t KIB = 1024;

// longer names are cut by the kernel
constexpr size_t COMM_LENGTH = 15;

// after the name, counting from the state, which is the 3rd field in proc(5)
constexpr size_t PPID_WORD    = 4 - 3;
constexpr size_t FLAGS_WORD   = 9 - 3;
constexpr size_t UTIME_WORD   = 14 - 3;
constexpr size_t STIME_WORD   = 15 - 3;
constexpr size_t NICE_WORD    = 19 - 3;
constexpr size_t THREADS_WORD = 20 - 3;
constexpr size_t START_WORD   = 22 - 3;

// in the flags, from linux/sched.h
constexpr uint64_t PF_KTHREAD = 0x00200000;

// in "Uid:" there's the real one, then the effective one
constexpr size_t EFFECTIVE_UID = 1;

// nix's wrappers run e.g. ".Hyprland-wrapped", or ".Hyprland-wrapped_" for a wrapper of a wrapper. The kernel might've cut it, e.g. to ".Hyprland-wrapp"
static std::string_view unwrapped(std::string_view name) {
    if (!name.starts_with('.'))
        return name;

    constexpr std::string_view WRAPPED = "-wrapped";

    for (auto dash = name.rfind('-'); dash != std::string_view::npos && dash > 1; dash = name.rfind('-', dash - 1)) {
        const auto REST = name.substr(dash);

        if (REST.starts_with(WRAPPED) || (name.size() == COMM_LENGTH && WRAPPED.starts_with(REST)))
            return name.substr(1, dash - 1);
    }

    return name;
}

std::string Proc::processName(std::string_view comm, std::string_view cmdline) {
    // some, e.g. electron, put all of their arguments in argv[0]
    const auto ARGV0     = cmdline.substr(0, cmdline.find_first_of(std::string_view{"\0 ", 2}));
    const auto SLASH     = ARGV0.rfind('/');
    const auto CANDIDATE = SLASH == std::string_view::npos ? ARGV0 : ARGV0.substr(SLASH + 1);

    const auto CUT     = comm.size() == COMM_LENGTH && CANDIDATE.starts_with(comm);
    const auto WRAPPER = std::format(".{}-wrapped", CANDIDATE).starts_with(comm);

    // kernel threads have no cmdline. Anything that doesn't match is something else, e.g. "Isolated Web Co" in "firefox"
    const auto NAME = !CANDIDATE.empty() && (CUT || WRAPPER) ? CANDIDATE : comm;

    return std::string{unwrapped(NAME)};
}

std::optional<Proc::SProcessStat> Proc::parseProcessStat(std::string_view stat) {
    // e.g. "1234 (a (b) c) S 1 ...", the name can have anything in it
    const auto OPEN  = stat.find('(');
    const auto CLOSE = stat.rfind(')');
    if (OPEN == std::string_view::npos || CLOSE == std::string_view::npos || CLOSE < OPEN)
        return std::nullopt;

    const auto WORDS = words(stat.substr(CLOSE + 1));
    if (WORDS.size() <= START_WORD)
        return std::nullopt;

    const auto PPID    = number(WORDS[PPID_WORD]);
    const auto FLAGS   = number(WORDS[FLAGS_WORD]);
    const auto UTIME   = number(WORDS[UTIME_WORD]);
    const auto STIME   = number(WORDS[STIME_WORD]);
    const auto NICE    = signedNumber(WORDS[NICE_WORD]);
    const auto THREADS = number(WORDS[THREADS_WORD]);
    const auto START   = number(WORDS[START_WORD]);
    if (!PPID || !FLAGS || !UTIME || !STIME || !NICE || !THREADS || !START)
        return std::nullopt;

    return SProcessStat{
        .name      = std::string{stat.substr(OPEN + 1, CLOSE - OPEN - 1)},
        .parent    = sc<int32_t>(*PPID),
        .cpuTime   = *UTIME + *STIME,
        .threads   = sc<uint32_t>(*THREADS),
        .nice      = sc<int32_t>(*NICE),
        .startTime = *START,
        .kernel    = (*FLAGS & PF_KTHREAD) != 0,
        .state     = WORDS[0].front(),
    };
}

// the words of the line that starts with key, e.g. "Uid:", after it. There's a lot of lines, splitting all of them is slow
static std::vector<std::string_view> field(std::string_view text, std::string_view key) {
    for (size_t at = 0; at < text.size();) {
        const auto END = std::min(text.find('\n', at), text.size());

        if (text.substr(at, END - at).starts_with(key))
            return Proc::words(text.substr(at + key.size(), END - at - key.size()));

        at = END + 1;
    }

    return {};
}

std::optional<Proc::SProcessStatus> Proc::parseProcessStatus(std::string_view status) {
    // e.g. "Uid:	1000	1000	1000	1000"
    const auto UID = field(status, "Uid:");
    if (UID.size() <= EFFECTIVE_UID)
        return std::nullopt;

    const auto VALUE = number(UID[EFFECTIVE_UID]);
    if (!VALUE)
        return std::nullopt;

    // e.g. "VmRSS:	   12345 kB", kernel threads have none
    const auto kibibytes = [status](std::string_view key) {
        const auto VALUE = field(status, key);
        return VALUE.empty() ? 0 : number(VALUE[0]).value_or(0) * KIB;
    };

    return SProcessStatus{
        .uid    = sc<uint32_t>(*VALUE),
        .memory = kibibytes("VmRSS:"),
        .swap   = kibibytes("VmSwap:"),
    };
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

    // only the ones that might need it, it's another file for each
    auto name = PARSED_STAT->name;
    if (name.size() == COMM_LENGTH || name.starts_with('.'))
        name = Proc::processName(name, Proc::readFile(std::format("/proc/{}/cmdline", pid)).value_or(""));

    const auto IO = Proc::parseProcessIo(Proc::readFile(std::format("/proc/{}/io", pid)).value_or(""));

    return Proc::SProcess{
        .pid       = pid,
        .parent    = PARSED_STAT->parent,
        .name      = std::move(name),
        .uid       = PARSED_STATUS->uid,
        .cpuTime   = PARSED_STAT->cpuTime,
        .memory    = PARSED_STATUS->memory,
        .swap      = PARSED_STATUS->swap,
        .threads   = PARSED_STAT->threads,
        .nice      = PARSED_STAT->nice,
        .startTime = PARSED_STAT->startTime,
        .kernel    = PARSED_STAT->kernel,
        .diskIo    = IO ? std::optional{IO->read + IO->written} : std::nullopt,
        .state     = PARSED_STAT->state,

        // kernel threads are all in the root
        .service = PARSED_STAT->kernel ? std::string{} : Proc::cgroupService(Proc::readCgroupPath(pid)),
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
