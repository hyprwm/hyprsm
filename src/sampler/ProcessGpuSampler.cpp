#include "ProcessGpuSampler.hpp"

#include <algorithm>

// samples, a process that started using a gpu later shows up by then
constexpr size_t                         LOOK_FOR_FDS_EVERY = 10;

std::unordered_map<int32_t, SProcessGpu> CProcessGpuSampler::sample(const std::vector<int32_t>& pids, std::optional<double> elapsed) {
    const auto LOOK_AGAIN = ++m_sinceLookingForFds >= LOOK_FOR_FDS_EVERY;
    if (LOOK_AGAIN)
        m_sinceLookingForFds = 0;

    std::unordered_map<int32_t, std::vector<std::string>>                   fds;
    std::unordered_map<uint64_t, std::unordered_map<std::string, uint64_t>> engines;
    std::unordered_map<int32_t, SProcessGpu>                                result;

    for (const auto PID : pids) {
        // new ones are looked at right away
        const auto KNOWN = m_fds.find(PID);
        auto&      mine  = fds[PID];
        mine             = LOOK_AGAIN || KNOWN == m_fds.end() ? Proc::drmFds(PID) : std::move(KNOWN->second);

        if (mine.empty())
            continue;

        SProcessGpu usage;

        for (auto& client : Proc::readDrmClients(PID, mine)) {
            usage.memory += client.vram;

            if (const auto LAST = m_engines.find(client.id); elapsed && LAST != m_engines.end())
                usage.busy += Proc::drmBusy(LAST->second, client.engines, *elapsed);

            engines.emplace(client.id, std::move(client.engines));
        }

        usage.busy = std::min(usage.busy, 1.0);
        result.emplace(PID, usage);
    }

    // the gone ones are forgotten
    m_fds     = std::move(fds);
    m_engines = std::move(engines);

    return result;
}
