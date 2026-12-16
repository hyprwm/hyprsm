#include "ProcessFilter.hpp"

#include "../apps/Groups.hpp"

#include <algorithm>
#include <cctype>
#include <string>

#include <hyprutils/string/String.hpp>

static bool containsText(std::string_view text, std::string_view part) {
    const auto IT = std::ranges::search(text, part, [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); });
    return !IT.empty();
}

bool UI::processMatches(const Proc::SProcessUsage& process, std::string_view filter) {
    filter = Hyprutils::String::trim(filter);

    if (filter.empty())
        return true;

    return containsText(process.name, filter) || std::to_string(process.pid) == filter;
}

void UI::filterGroups(std::vector<Apps::SProcessGroup>& groups, std::string_view filter) {
    std::erase_if(groups, [filter](auto& group) {
        if (processMatches(group.summary, filter))
            return false;

        std::erase_if(group.processes, [filter](const auto& process) { return !processMatches(process, filter); });
        return group.processes.empty();
    });
}
