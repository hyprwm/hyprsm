#include "ProcessSort.hpp"

#include "../apps/Groups.hpp"
#include "../helpers/Memory.hpp"
#include "../proc/Parse.hpp"
#include "../proc/ProcessList.hpp"
#include "../proc/Users.hpp"

#include <algorithm>
#include <cctype>
#include <compare>
#include <format>
#include <string_view>

static std::weak_ordering compareText(std::string_view a, std::string_view b) {
    return std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end(),
                                                  [](unsigned char x, unsigned char y) { return std::weak_order(std::tolower(x), std::tolower(y)); });
}

static std::weak_ordering compare(const Proc::SProcessUsage& a, const Proc::SProcessUsage& b, UI::eProcessColumn column, CUsers& users) {
    switch (column) {
        case UI::PROCESS_COLUMN_NAME: return compareText(a.name, b.name);
        case UI::PROCESS_COLUMN_PID: return a.pid <=> b.pid;
        case UI::PROCESS_COLUMN_USER: return compareText(users.name(a.uid), users.name(b.uid));
        case UI::PROCESS_COLUMN_CPU: return std::weak_order(a.cpu, b.cpu);
        case UI::PROCESS_COLUMN_MEMORY: return a.memory <=> b.memory;

        // what's not known is the least
        case UI::PROCESS_COLUMN_DISK: return std::weak_order(a.disk.value_or(-1), b.disk.value_or(-1));
        case UI::PROCESS_COLUMN_GPU: return std::weak_order(a.gpu.value_or(-1), b.gpu.value_or(-1));
        default: return std::weak_ordering::equivalent;
    }
}

bool UI::processBefore(const Proc::SProcessUsage& a, const Proc::SProcessUsage& b, const SProcessSort& sort, CUsers& users) {
    const auto ORDER = compare(a, b, sort.column, users);
    if (ORDER == std::weak_ordering::equivalent)
        return a.pid < b.pid;

    return sort.descending ? ORDER == std::weak_ordering::greater : ORDER == std::weak_ordering::less;
}

void UI::sortProcesses(std::vector<Proc::SProcessUsage>& processes, const SProcessSort& sort, CUsers& users) {
    std::ranges::sort(processes, [&sort, &users](const auto& a, const auto& b) { return processBefore(a, b, sort, users); });
}

void UI::sortGroups(std::vector<Apps::SProcessGroup>& groups, const SProcessSort& sort, CUsers& users) {
    for (auto& group : groups) {
        sortProcesses(group.processes, sort, users);
    }

    std::ranges::sort(groups, [&sort, &users](const auto& a, const auto& b) { return processBefore(a.summary, b.summary, sort, users); });
}

std::string UI::serializeSort(const SProcessSort& sort) {
    return std::format("{}:{}", sc<int>(sort.column), sort.descending ? 1 : 0);
}

std::optional<UI::SProcessSort> UI::parseSort(std::string_view text) {
    const auto COLON = text.find(':');
    if (COLON == std::string_view::npos)
        return std::nullopt;

    const auto COLUMN     = Proc::number(text.substr(0, COLON));
    const auto DESCENDING = Proc::number(text.substr(COLON + 1));
    if (!COLUMN || *COLUMN >= PROCESS_COLUMN_COUNT || !DESCENDING || *DESCENDING > 1)
        return std::nullopt;

    return SProcessSort{.column = sc<eProcessColumn>(*COLUMN), .descending = *DESCENDING == 1};
}

UI::SProcessSort UI::nextSort(const SProcessSort& current, eProcessColumn clicked) {
    if (current.column == clicked)
        return {.column = clicked, .descending = !current.descending};

    const auto TEXT = clicked == PROCESS_COLUMN_NAME || clicked == PROCESS_COLUMN_USER;
    return {.column = clicked, .descending = !TEXT};
}
