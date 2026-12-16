#pragma once

#include "BatterySampler.hpp"
#include "DiskSampler.hpp"
#include "GpuSampler.hpp"
#include "History.hpp"
#include "NetworkSampler.hpp"
#include "ProcessGpuSampler.hpp"

#include "../apps/AppFinder.hpp"

#include "../proc/Cpu.hpp"
#include "../proc/CpuInfo.hpp"
#include "../proc/MemInfo.hpp"
#include "../proc/Pressure.hpp"
#include "../proc/Sensors.hpp"
#include "../proc/ProcessList.hpp"

#include <chrono>
#include <optional>
#include <unordered_set>
#include <vector>

#include <hyprutils/signal/Signal.hpp>

// what the system is doing, from the latest sample
struct SSample {
    std::vector<Proc::SProcessUsage> processes;

    // 0 - 1, of each core. Zeros in the first one
    std::vector<double>           cores;

    std::optional<Proc::SMemInfo> memory;

    // of the processes connected to the display
    std::unordered_set<int32_t> apps;

    // in kHz, on average
    std::optional<uint64_t> cpuSpeed;

    // of all of the processes
    size_t                threads = 0;

    std::optional<double> uptime;

    // in °C, nothing if there's no sensor for it, e.g. in a virtual machine
    std::optional<double>     cpuTemperature;

    std::vector<Proc::SHwmon> hwmons;

    // how much was waited for each, of the whole system
    std::optional<Proc::SPressure> cpuPressure;
    std::optional<Proc::SPressure> memoryPressure;
    std::optional<Proc::SPressure> ioPressure;
};

// reads the system when it's told to, and keeps some history of it
class CSampler {
  public:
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
    void                          sampleProcessGpus(std::optional<double> elapsed);
    void                          sampleCpu(const std::optional<Proc::SCpuStat>& cpu);
    void                          sampleMemory();

    SSample                       m_latest;
    Proc::SCpuInfo                m_cpuInfo;
    CProcessList                  m_processList;
    CProcessGpuSampler            m_processGpus;
    CAppFinder                    m_appFinder;
    std::optional<Proc::SCpuStat> m_lastCpu;

    CHistory                      m_cpuHistory;
    CHistory                      m_memoryHistory;
    CHistory                      m_swapHistory;

    CDiskSampler                  m_disks;
    CNetworkSampler               m_network;
    CGpuSampler                   m_gpus;
    CBatterySampler               m_batteries;

    double                        m_interval = 1;

    // when the last sample was taken
    std::optional<std::chrono::steady_clock::time_point> m_lastSample;
};
