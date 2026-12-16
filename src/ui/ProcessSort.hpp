#pragma once

#include "ProcessColumns.hpp"

#include <vector>

namespace Proc {
    struct SProcessUsage;
}

class CUsers;

namespace UI {
    // by name, they don't move around as much
    struct SProcessSort {
        eProcessColumn column     = PROCESS_COLUMN_NAME;
        bool           descending = false;
    };

    // ties by pid, so they don't jump around. Names regardless of the case
    void sortProcesses(std::vector<Proc::SProcessUsage>& processes, const SProcessSort& sort, CUsers& users);

    // the same column turns it around, another one starts the way it's usually wanted: names from A, the biggest numbers first
    SProcessSort nextSort(const SProcessSort& current, eProcessColumn clicked);
}
