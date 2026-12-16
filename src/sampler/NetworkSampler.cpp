#include "NetworkSampler.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

double Sampling::rate(uint64_t before, uint64_t after, double elapsed) {
    if (elapsed <= 0 || after < before)
        return 0;

    return sc<double>(after - before) / elapsed;
}

void CNetworkSampler::sample(std::optional<double> elapsed) {
    const auto                                          STATS = Proc::readNetworkStats();

    std::vector<SInterfaceSample>                       interfaces;
    std::unordered_map<std::string, Proc::SNetworkStat> last;

    for (auto& info : Proc::readInterfaces()) {
        const auto STAT = std::ranges::find(STATS, info.name, &Proc::SNetworkStat::name);
        if (STAT == STATS.end())
            continue;

        // the ones that were there keep their history
        const auto OLD       = std::ranges::find(m_interfaces, info.name, [](const auto& interface) { return interface.info.name; });
        auto&      interface = OLD != m_interfaces.end() ? interfaces.emplace_back(std::move(*OLD)) : interfaces.emplace_back();

        interface.info          = std::move(info);
        interface.totalReceived = STAT->received;
        interface.totalSent     = STAT->sent;

        if (const auto BEFORE = m_last.find(STAT->name); elapsed && BEFORE != m_last.end()) {
            interface.receiveRate = Sampling::rate(BEFORE->second.received, STAT->received, *elapsed);
            interface.sendRate    = Sampling::rate(BEFORE->second.sent, STAT->sent, *elapsed);
            interface.receiveHistory.push(interface.receiveRate);
            interface.sendHistory.push(interface.sendRate);
        }

        last.emplace(STAT->name, *STAT);
    }

    m_interfaces = std::move(interfaces);
    m_last       = std::move(last);
}

const std::vector<SInterfaceSample>& CNetworkSampler::interfaces() const {
    return m_interfaces;
}
