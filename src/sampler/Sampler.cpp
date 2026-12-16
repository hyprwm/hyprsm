#include "Sampler.hpp"

#include "../helpers/Memory.hpp"

#include <cmath>
#include <utility>

CSampler::CSampler(PostFn post) : m_post(std::move(post)) {
    m_reader.sample();
    m_snapshot = m_reader.snapshot();

    m_thread = std::jthread([this](std::stop_token stop) { run(std::move(stop)); });
}

void CSampler::sample() {
    {
        std::scoped_lock lock(m_mutex);

        // it'd only pile up when reading is slower than sampling
        if (m_busy)
            return;

        m_wanted = true;
    }

    m_wake.notify_one();
}

void CSampler::setInterval(double interval) {
    m_interval = interval;

    std::scoped_lock lock(m_mutex);
    m_resetHistory = true;
}

void CSampler::run(std::stop_token stop) {
    while (true) {
        bool reset = false;

        {
            std::unique_lock lock(m_mutex);
            if (!m_wake.wait(lock, stop, [this] { return m_wanted; }))
                return;

            m_wanted = false;
            m_busy   = true;
            reset    = std::exchange(m_resetHistory, false);
        }

        if (reset)
            m_reader.resetHistory();

        m_reader.sample();

        {
            std::scoped_lock lock(m_inbox->mutex);
            m_inbox->snapshot = m_reader.snapshot();
        }

        {
            std::scoped_lock lock(m_mutex);
            m_busy = false;
        }

        m_post([inbox = AWP<SInbox>{m_inbox}, this] {
            if (inbox.lock())
                receive();
        });
    }
}

void CSampler::receive() {
    std::optional<SSnapshot> snapshot;

    {
        std::scoped_lock lock(m_inbox->mutex);
        snapshot = std::exchange(m_inbox->snapshot, std::nullopt);
    }

    if (!snapshot)
        return;

    m_snapshot = std::move(*snapshot);
    m_events.sampled.emit();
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

const CHistory& CSampler::temperatureHistory() const {
    return m_snapshot.temperatureHistory;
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
