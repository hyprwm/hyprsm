#pragma once

#include "../proc/ProcessList.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

// the command lines of processes. They're only read again when a process runs something else, which changes its name
class CCommandLines {
  public:
    // of a pid, with spaces between the arguments
    using ReadFn = std::function<std::string(int32_t)>;

    // from /proc without one
    explicit CCommandLines(ReadFn read = nullptr);

    // of each of them, in place. Kernel threads have none. The ones that are gone are forgotten
    void fill(std::vector<Proc::SProcessUsage>& processes);

  private:
    struct SEntry {
        // what it was called when it was read
        std::string name;
        std::string commandLine;
    };

    ReadFn                              m_read;
    std::unordered_map<int32_t, SEntry> m_entries;
};
