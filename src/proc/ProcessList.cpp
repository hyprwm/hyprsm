#include "ProcessList.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

std::vector<Proc::SProcessUsage> CProcessList::update(std::vector<Proc::SProcess> processes, uint64_t cpuTotal, std::optional<double> elapsed) {
    const auto                            ELAPSED = cpuTotal > m_cpuTotal ? cpuTotal - m_cpuTotal : 0;

    std::vector<Proc::SProcessUsage>      result;
    std::unordered_map<int32_t, uint64_t> cpuTimes;
    std::unordered_map<int32_t, uint64_t> diskIo;
    result.reserve(processes.size());
    cpuTimes.reserve(processes.size());

    for (auto& process : processes) {
        double     cpu  = 0;
        const auto LAST = m_cpuTimes.find(process.pid);

        // new ones haven't been seen yet, and a reused pid might have less time than the last one
        if (ELAPSED > 0 && LAST != m_cpuTimes.end() && process.cpuTime >= LAST->second)
            cpu = std::min(1.0, sc<double>(process.cpuTime - LAST->second) / sc<double>(ELAPSED));

        cpuTimes.emplace(process.pid, process.cpuTime);

        // like with the cpu, a reused pid might've done less
        std::optional<double> disk;
        if (process.diskIo) {
            const auto LAST_IO = m_diskIo.find(process.pid);
            if (elapsed && *elapsed > 0 && LAST_IO != m_diskIo.end() && *process.diskIo >= LAST_IO->second)
                disk = sc<double>(*process.diskIo - LAST_IO->second) / *elapsed;

            diskIo.emplace(process.pid, *process.diskIo);
        }

        result.emplace_back(Proc::SProcessUsage{
            .pid       = process.pid,
            .parent    = process.parent,
            .name      = std::move(process.name),
            .uid       = process.uid,
            .cpu       = cpu,
            .memory    = process.memory,
            .swap      = process.swap,
            .kernel    = process.kernel,
            .threads   = process.threads,
            .nice      = process.nice,
            .startTime = process.startTime,
            .disk      = disk,
            .state     = process.state,
            .service   = std::move(process.service),
        });
    }

    // the ones that are gone are forgotten
    m_cpuTimes = std::move(cpuTimes);
    m_cpuTotal = cpuTotal;
    m_diskIo   = std::move(diskIo);

    return result;
}
