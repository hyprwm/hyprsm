#pragma once

#include "ProcessColumns.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    struct SProcessUsage;
}

namespace Apps {
    struct SProcessGroup;
}

class CUsers;

namespace UI {
    // by name, they don't move around as much
    struct SProcessSort {
        eProcessColumn column     = PROCESS_COLUMN_NAME;
        bool           descending = false;
    };

    // ties by pid, so they don't jump around. Names regardless of the case
    bool processBefore(const Proc::SProcessUsage& a, const Proc::SProcessUsage& b, const SProcessSort& sort, CUsers& users);
    void sortProcesses(std::vector<Proc::SProcessUsage>& processes, const SProcessSort& sort, CUsers& users);

    // by what all of their processes use, and the processes in each of them too
    void sortGroups(std::vector<Apps::SProcessGroup>& groups, const SProcessSort& sort, CUsers& users);

    // e.g. "3:1" for the cpu, descending
    std::string                 serializeSort(const SProcessSort& sort);
    std::optional<SProcessSort> parseSort(std::string_view text);

    // the same column turns it around, another one starts the way it's usually wanted: names from A, the biggest numbers first
    SProcessSort nextSort(const SProcessSort& current, eProcessColumn clicked);
}
