#pragma once

#include <string_view>
#include <vector>

namespace Apps {
    struct SProcessGroup;
}

namespace Proc {
    struct SProcessUsage;
}

namespace UI {
    // by its name regardless of the case, or by its pid. Everything matches nothing
    bool processMatches(const Proc::SProcessUsage& process, std::string_view filter);

    // a group that matches stays as it is, otherwise it's only what matches in it
    void filterGroups(std::vector<Apps::SProcessGroup>& groups, std::string_view filter);
}
