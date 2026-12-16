#pragma once

#include "SystemReader.hpp"

#include <cstddef>
#include <vector>

#include <hyprutils/signal/Signal.hpp>

// what the system is doing, as of the latest sample, with some history of it
class CSampler {
  public:
    // there's a sample from the start
    CSampler();

    CSampler(const CSampler&) = delete;
    CSampler(CSampler&&)      = delete;

    void sample();

    // in seconds, how often it's sampled. The history starts over, it'd mean something else
    void setInterval(double interval);

    // of the history, e.g. 60 when it's every second
    size_t         historySeconds() const;

    const SSample& latest() const;

    // what doesn't change, read once
    const Proc::SCpuInfo& cpuInfo() const;

    // 0 - 1, of all of the cores together. Empty until there are two samples to compare
    const CHistory& cpuHistory() const;

    // 0 - 1, of what there is
    const CHistory& memoryHistory() const;
    const CHistory& swapHistory() const;

    // the physical ones, by name
    const std::vector<SDiskSample>& disks() const;

    // without loopback, by name
    const std::vector<SInterfaceSample>& interfaces() const;

    // the ones that say how busy they are, by name
    const std::vector<SGpuSample>& gpus() const;

    // the system's first, then peripherals'
    const std::vector<SBatterySample>& batteries() const;

    struct {
        Hyprutils::Signal::CSignalT<> sampled;
    } m_events;

  private:
    CSystemReader m_reader;
    SSnapshot     m_snapshot;
    double        m_interval = 1;
};
