#include "GpuSampler.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

void CGpuSampler::sample(const std::vector<Proc::SHwmon>& hwmons) {
    std::vector<SGpuSample> gpus;

    for (auto& gpu : Proc::readGpus()) {
        // the ones that were there keep their history
        const auto OLD    = std::ranges::find(m_gpus, gpu.name, [](const auto& sample) { return sample.gpu.name; });
        auto&      sample = OLD != m_gpus.end() ? gpus.emplace_back(std::move(*OLD)) : gpus.emplace_back();

        sample.gpu = std::move(gpu);

        const auto HWMON   = Proc::deviceHwmon(hwmons, sample.gpu.device);
        sample.temperature = HWMON && !HWMON->temperatures.empty() ? std::optional{HWMON->temperatures.front().celsius} : std::nullopt;
        sample.power       = HWMON ? HWMON->power : std::nullopt;
        sample.fan         = HWMON && !HWMON->fans.empty() ? std::optional{HWMON->fans.front().rpm} : std::nullopt;

        sample.busyHistory.push(sample.gpu.busy);
        sample.vramHistory.push(sample.gpu.vramTotal > 0 ? sc<double>(sample.gpu.vramUsed) / sc<double>(sample.gpu.vramTotal) : 0);
    }

    m_gpus = std::move(gpus);
}

const std::vector<SGpuSample>& CGpuSampler::gpus() const {
    return m_gpus;
}
