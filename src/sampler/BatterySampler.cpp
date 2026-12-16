#include "BatterySampler.hpp"

#include <algorithm>

void CBatterySampler::sample() {
    std::vector<SBatterySample> batteries;

    for (auto& battery : Proc::readBatteries()) {
        // the ones that were there keep their history
        const auto OLD    = std::ranges::find(m_batteries, battery.name, [](const auto& sample) { return sample.battery.name; });
        auto&      sample = OLD != m_batteries.end() ? batteries.emplace_back(std::move(*OLD)) : batteries.emplace_back();

        sample.battery = std::move(battery);

        if (sample.battery.charge)
            sample.chargeHistory.push(*sample.battery.charge);
    }

    m_batteries = std::move(batteries);
}

const std::vector<SBatterySample>& CBatterySampler::batteries() const {
    return m_batteries;
}
