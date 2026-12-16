#pragma once

#include <string_view>
#include <vector>

namespace Apps {
    struct SProcessGroup;
}

namespace Proc {
    struct SProcessUsage;
}

class CUsers;

namespace UI {
    // by its name or command line regardless of the case, by its pid, or by the whole name of its user. Everything matches nothing
    bool processMatches(const Proc::SProcessUsage& process, std::string_view user, std::string_view filter);

    // a group that matches stays as it is, otherwise it's only what matches in it
    void filterGroups(std::vector<Apps::SProcessGroup>& groups, std::string_view filter, CUsers& users);
}
