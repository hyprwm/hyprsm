#include "Signal.hpp"

#include "../helpers/Logger.hpp"

#include <cerrno>
#include <system_error>

#include <algorithm>
#include <csignal>

#include <sys/resource.h>

constexpr int MIN_NICE = -20;
constexpr int MAX_NICE = 19;

static bool   sendSignal(int32_t pid, int signal) {
    if (::kill(pid, signal) == 0)
        return true;

    g_logger->log(LOG_WARN, "Couldn't send signal {} to {}: {}", signal, pid, std::error_code{errno, std::generic_category()}.message());
    return false;
}

bool Proc::terminate(int32_t pid) {
    return sendSignal(pid, SIGTERM);
}

bool Proc::kill(int32_t pid) {
    return sendSignal(pid, SIGKILL);
}

bool Proc::suspend(int32_t pid) {
    return sendSignal(pid, SIGSTOP);
}

bool Proc::resume(int32_t pid) {
    return sendSignal(pid, SIGCONT);
}

bool Proc::changePriority(int32_t pid, int delta) {
    // -1 is a valid niceness, only errno tells it apart from a failure
    errno           = 0;
    const auto NICE = getpriority(PRIO_PROCESS, sc<id_t>(pid));
    if (errno != 0)
        return false;

    if (setpriority(PRIO_PROCESS, sc<id_t>(pid), std::clamp(NICE - delta, MIN_NICE, MAX_NICE)) == 0)
        return true;

    g_logger->log(LOG_WARN, "Couldn't change the priority of {}: {}", pid, std::error_code{errno, std::generic_category()}.message());
    return false;
}
