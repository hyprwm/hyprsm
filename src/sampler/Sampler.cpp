#include "Sampler.hpp"

#include "../helpers/Memory.hpp"

#include <cmath>

CSampler::CSampler() {
    m_reader.sample();
    m_snapshot = m_reader.snapshot();
}

void CSampler::sample() {
    m_reader.sample();
    m_snapshot = m_reader.snapshot();

    m_events.sampled.emit();
}

void CSampler::setInterval(double interval) {
    m_interval = interval;
    m_reader.resetHistory();
}

size_t CSampler::historySeconds() const {
    return sc<size_t>(std::round(sc<double>(DEFAULT_HISTORY_LENGTH) * m_interval));
}

const SSample& CSampler::latest() const {
    return m_snapshot.sample;
}

const Proc::SCpuInfo& CSampler::cpuInfo() const {
    return m_reader.cpuInfo();
}

const CHistory& CSampler::cpuHistory() const {
    return m_snapshot.cpuHistory;
}

const CHistory& CSampler::memoryHistory() const {
    return m_snapshot.memoryHistory;
}

const CHistory& CSampler::swapHistory() const {
    return m_snapshot.swapHistory;
}

const std::vector<SDiskSample>& CSampler::disks() const {
    return m_snapshot.disks;
}

const std::vector<SInterfaceSample>& CSampler::interfaces() const {
    return m_snapshot.interfaces;
}

const std::vector<SGpuSample>& CSampler::gpus() const {
    return m_snapshot.gpus;
}

const std::vector<SBatterySample>& CSampler::batteries() const {
    return m_snapshot.batteries;
}
