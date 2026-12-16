#include "ProcessFilter.hpp"

#include "../apps/Groups.hpp"
#include "../proc/Users.hpp"

#include <algorithm>
#include <cctype>
#include <string>

#include <hyprutils/string/String.hpp>

static bool containsText(std::string_view text, std::string_view part) {
    const auto IT = std::ranges::search(text, part, [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); });
    return !IT.empty();
}

static bool sameText(std::string_view a, std::string_view b) {
    return std::ranges::equal(a, b, [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
}

bool UI::processMatches(const Proc::SProcessUsage& process, std::string_view user, std::string_view filter) {
    filter = Hyprutils::String::trim(filter);

    if (filter.empty())
        return true;

    // a part of a user's name would match most of everything
    return containsText(process.name, filter) || containsText(process.commandLine, filter) || std::to_string(process.pid) == filter || sameText(user, filter);
}

void UI::filterGroups(std::vector<Apps::SProcessGroup>& groups, std::string_view filter, CUsers& users) {
    const auto matches = [filter, &users](const Proc::SProcessUsage& process) { return processMatches(process, users.name(process.uid), filter); };

    std::erase_if(groups, [&matches](auto& group) {
        if (matches(group.summary))
            return false;

        std::erase_if(group.processes, [&matches](const auto& process) { return !matches(process); });
        return group.processes.empty();
    });
}
