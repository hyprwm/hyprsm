#pragma once

#include "../proc/ProcessList.hpp"

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

namespace Apps {
    // processes that are shown as one
    struct SProcessGroup {
        // the same between samples, to remember it by: the app's pid, or the name
        std::string                      key;
        std::vector<Proc::SProcessUsage> processes;

        // in place of them while it's collapsed: the first one's, with what all of them use
        Proc::SProcessUsage summary;
    };

    struct SAppGroups {
        std::vector<SProcessGroup> apps;

        // the ones that aren't any app's
        std::vector<Proc::SProcessUsage> rest;
    };

    // each app with what it started, apart from what's an app itself: e.g. a browser started from a terminal is its own
    SAppGroups groupApps(std::vector<Proc::SProcessUsage> processes, const std::unordered_set<int32_t>& apps);

    // the ones named the same together
    std::vector<SProcessGroup> groupByName(std::vector<Proc::SProcessUsage> processes);

    // the ones in the same systemd service together, named after it, e.g. "pipewire". The rest by their names
    std::vector<SProcessGroup> groupByService(std::vector<Proc::SProcessUsage> processes);
}
