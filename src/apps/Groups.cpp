#include "Groups.hpp"

#include <algorithm>
#include <functional>
#include <optional>
#include <string_view>
#include <unordered_map>

// parents can't go in a circle, but a broken read shouldn't hang
constexpr size_t MAX_DEPTH = 256;

// of the keys of groups by service, and what's cut from the services' names
constexpr std::string_view NAME_PREFIX    = "name:";
constexpr std::string_view SERVICE_PREFIX = "service:";
constexpr std::string_view SERVICE_SUFFIX = ".service";

static Apps::SProcessGroup makeGroup(std::string&& key, std::vector<Proc::SProcessUsage>&& processes) {
    Apps::SProcessGroup group = {.key = std::move(key), .processes = std::move(processes)};

    group.summary         = group.processes.front();
    group.summary.cpu     = 0;
    group.summary.memory  = 0;
    group.summary.swap    = 0;
    group.summary.threads = 0;

    // what isn't known of any of them isn't known of the group
    const auto add = []<typename T>(std::optional<T>& sum, const std::optional<T>& value) {
        if (value)
            sum = sum.value_or(0) + *value;
    };

    group.summary.disk.reset();
    group.summary.gpu.reset();
    group.summary.gpuMemory.reset();

    for (const auto& process : group.processes) {
        group.summary.cpu += process.cpu;
        group.summary.memory += process.memory;
        group.summary.swap += process.swap;
        group.summary.threads += process.threads;

        add(group.summary.disk, process.disk);
        add(group.summary.gpu, process.gpu);
        add(group.summary.gpuMemory, process.gpuMemory);
    }

    if (group.summary.gpu)
        group.summary.gpu = std::min(*group.summary.gpu, 1.0);

    return group;
}

Apps::SAppGroups Apps::groupApps(std::vector<Proc::SProcessUsage> processes, const std::unordered_set<int32_t>& apps) {
    std::unordered_map<int32_t, int32_t> parents;
    for (const auto& process : processes) {
        parents.emplace(process.pid, process.parent);
    }

    // the closest app up the parents, 0 if there's none
    const auto appOf = [&parents, &apps](int32_t pid) {
        for (size_t depth = 0; depth < MAX_DEPTH && pid > 0; ++depth) {
            // an app that's gone isn't one anymore, what it started is the rest's
            const auto IT = parents.find(pid);
            if (IT == parents.end())
                return 0;

            if (apps.contains(pid))
                return pid;

            pid = IT->second;
        }

        return 0;
    };

    // in the order they come, with the app itself first
    std::vector<int32_t>                                          order;
    std::unordered_map<int32_t, std::vector<Proc::SProcessUsage>> members;
    SAppGroups                                                    result;

    for (auto& process : processes) {
        const auto APP = appOf(process.pid);
        if (APP == 0) {
            result.rest.emplace_back(std::move(process));
            continue;
        }

        auto& group = members[APP];
        if (group.empty())
            order.emplace_back(APP);

        if (process.pid == APP)
            group.insert(group.begin(), std::move(process));
        else
            group.emplace_back(std::move(process));
    }

    for (const auto APP : order) {
        result.apps.emplace_back(makeGroup(std::to_string(APP), std::move(members[APP])));
    }

    return result;
}

// together by key, in the order they come
static std::vector<Apps::SProcessGroup> groupBy(std::vector<Proc::SProcessUsage> processes, const std::function<std::string(const Proc::SProcessUsage&)>& keyOf) {
    std::vector<std::string>                                          order;
    std::unordered_map<std::string, std::vector<Proc::SProcessUsage>> members;

    for (auto& process : processes) {
        auto  key   = keyOf(process);
        auto& group = members[key];
        if (group.empty())
            order.emplace_back(std::move(key));

        group.emplace_back(std::move(process));
    }

    std::vector<Apps::SProcessGroup> result;
    result.reserve(order.size());

    for (auto& key : order) {
        auto processes = std::move(members[key]);
        result.emplace_back(makeGroup(std::move(key), std::move(processes)));
    }

    return result;
}

std::vector<Apps::SProcessGroup> Apps::groupByName(std::vector<Proc::SProcessUsage> processes) {
    return groupBy(std::move(processes), &Proc::SProcessUsage::name);
}

std::vector<Apps::SProcessGroup> Apps::groupByService(std::vector<Proc::SProcessUsage> processes) {
    // apart, so a name can't be mistaken for a service
    auto groups = groupBy(std::move(processes), [](const Proc::SProcessUsage& process) {
        return process.service.empty() ? std::string{NAME_PREFIX} + process.name : std::string{SERVICE_PREFIX} + process.service;
    });

    for (auto& group : groups) {
        const auto& SERVICE = group.processes.front().service;
        if (SERVICE.empty())
            continue;

        group.summary.name = SERVICE.ends_with(SERVICE_SUFFIX) ? SERVICE.substr(0, SERVICE.size() - SERVICE_SUFFIX.size()) : SERVICE;
    }

    return groups;
}
