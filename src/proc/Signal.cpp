#include "Signal.hpp"

#include "../helpers/Logger.hpp"

#include <cerrno>
#include <system_error>

#include <csignal>

static bool sendSignal(int32_t pid, int signal) {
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
