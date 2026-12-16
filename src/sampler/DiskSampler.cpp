#include "DiskSampler.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

// what went backwards, e.g. a disk that came back, did nothing
static uint64_t delta(uint64_t before, uint64_t after) {
    return after > before ? after - before : 0;
}

SDiskRates Sampling::diskRates(const Proc::SDiskStat& before, const Proc::SDiskStat& after, double elapsed) {
    if (elapsed <= 0)
        return {};

    const auto DONE = delta(before.reads, after.reads) + delta(before.writes, after.writes);
    const auto TOOK = delta(before.readTime, after.readTime) + delta(before.writeTime, after.writeTime);

    return SDiskRates{
        .read         = sc<double>(delta(before.readBytes, after.readBytes)) / elapsed,
        .write        = sc<double>(delta(before.writtenBytes, after.writtenBytes)) / elapsed,
        .active       = std::clamp(sc<double>(delta(before.busyTime, after.busyTime)) / (elapsed * 1000), 0.0, 1.0),
        .responseTime = DONE > 0 ? std::optional{sc<double>(TOOK) / sc<double>(DONE)} : std::nullopt,
    };
}

void CDiskSampler::sample(std::optional<double> elapsed, const std::vector<Proc::SHwmon>& hwmons) {
    const auto                                       STATS = Proc::readDiskStats();

    std::vector<SDiskSample>                         disks;
    std::unordered_map<std::string, Proc::SDiskStat> last;

    for (const auto& name : Proc::physicalDisks()) {
        const auto STAT = std::ranges::find(STATS, name, &Proc::SDiskStat::name);
        auto       info = Proc::readDiskInfo(name);
        if (STAT == STATS.end() || !info)
            continue;

        // the ones that were there keep their history
        const auto OLD  = std::ranges::find(m_disks, name, [](const auto& disk) { return disk.info.name; });
        auto&      disk = OLD != m_disks.end() ? disks.emplace_back(std::move(*OLD)) : disks.emplace_back();
        disk.info       = std::move(*info);

        if (const auto BEFORE = m_last.find(name); elapsed && BEFORE != m_last.end()) {
            disk.rates = Sampling::diskRates(BEFORE->second, *STAT, *elapsed);
            disk.activeHistory.push(disk.rates.active);
            disk.readHistory.push(disk.rates.read);
            disk.writeHistory.push(disk.rates.write);
        }

        last.emplace(name, *STAT);
    }

    m_disks = std::move(disks);
    m_last  = std::move(last);
}

const std::vector<SDiskSample>& CDiskSampler::disks() const {
    return m_disks;
}
