#include "CommandLines.hpp"

#include "../proc/File.hpp"
#include "../proc/ProcessDetails.hpp"

#include <format>

static std::string readCommandLine(int32_t pid) {
    return Proc::parseCommandLine(Proc::readFile(std::format("/proc/{}/cmdline", pid)).value_or(""));
}

CCommandLines::CCommandLines(ReadFn read) : m_read(read ? std::move(read) : ReadFn{readCommandLine}) {
    ;
}

void CCommandLines::fill(std::vector<Proc::SProcessUsage>& processes) {
    std::unordered_map<int32_t, SEntry> entries;
    entries.reserve(processes.size());

    for (auto& process : processes) {
        if (process.kernel)
            continue;

        auto it = m_entries.find(process.pid);

        // a new one, or one that runs something else now, e.g. right after it forked
        if (it == m_entries.end() || it->second.name != process.name)
            it = m_entries.insert_or_assign(process.pid, SEntry{.name = process.name, .commandLine = m_read(process.pid)}).first;

        process.commandLine = it->second.commandLine;
        entries.emplace(process.pid, std::move(it->second));
    }

    m_entries = std::move(entries);
}
