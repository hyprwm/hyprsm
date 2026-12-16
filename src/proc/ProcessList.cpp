#include "ProcessList.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

std::vector<Proc::SProcessUsage> CProcessList::update(std::vector<Proc::SProcess> processes, uint64_t cpuTotal) {
    const auto                            ELAPSED = cpuTotal > m_cpuTotal ? cpuTotal - m_cpuTotal : 0;

    std::vector<Proc::SProcessUsage>      result;
    std::unordered_map<int32_t, uint64_t> cpuTimes;
    result.reserve(processes.size());
    cpuTimes.reserve(processes.size());

    for (auto& process : processes) {
        double     cpu  = 0;
        const auto LAST = m_cpuTimes.find(process.pid);

        // new ones haven't been seen yet, and a reused pid might have less time than the last one
        if (ELAPSED > 0 && LAST != m_cpuTimes.end() && process.cpuTime >= LAST->second)
            cpu = std::min(1.0, sc<double>(process.cpuTime - LAST->second) / sc<double>(ELAPSED));

        cpuTimes.emplace(process.pid, process.cpuTime);

        result.emplace_back(Proc::SProcessUsage{
            .pid    = process.pid,
            .parent = process.parent,
            .name   = std::move(process.name),
            .uid    = process.uid,
            .cpu    = cpu,
            .memory = process.memory,
            .kernel = process.kernel,
        });
    }

    // the ones that are gone are forgotten
    m_cpuTimes = std::move(cpuTimes);
    m_cpuTotal = cpuTotal;

    return result;
}
