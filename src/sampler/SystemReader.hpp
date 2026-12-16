#pragma once

#include "BatterySampler.hpp"
#include "CommandLines.hpp"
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
#include "../proc/Zram.hpp"

#include <chrono>
#include <optional>
#include <unordered_set>
#include <vector>

// what the system is doing, from the latest sample
struct SSample {
    std::vector<Proc::SProcessUsage> processes;

    // 0 - 1, of each core. Zeros in the first one
    std::vector<double>           cores;

    std::optional<Proc::SMemInfo> memory;

    // nothing without it
    std::optional<Proc::SZram> zram;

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

// all of what was read, to be shown
struct SSnapshot {
    SSample sample;

    // 0 - 1, of all of the cores together, and of the memory and swap there is
    CHistory cpuHistory    = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory memoryHistory = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory swapHistory   = CHistory{DEFAULT_HISTORY_LENGTH};

    // in °C, of the hottest sensor
    CHistory                      temperatureHistory = CHistory{DEFAULT_HISTORY_LENGTH};

    std::vector<SDiskSample>      disks;
    std::vector<SInterfaceSample> interfaces;
    std::vector<SGpuSample>       gpus;
    std::vector<SBatterySample>   batteries;
};

// reads the system when it's told to, and keeps some history of it
class CSystemReader {
  public:
    CSystemReader();

    CSystemReader(const CSystemReader&) = delete;
    CSystemReader(CSystemReader&&)      = delete;

    void sample();

    // the history starts over, it'd mean something else
    void resetHistory();

    // what was read, with the history
    SSnapshot snapshot() const;

    // what doesn't change, read once
    const Proc::SCpuInfo& cpuInfo() const;

  private:
    void                          sampleProcessGpus(std::optional<double> elapsed);
    void                          sampleCpu(const std::optional<Proc::SCpuStat>& cpu);
    void                          sampleMemory();

    SSample                       m_latest;
    Proc::SCpuInfo                m_cpuInfo;
    CProcessList                  m_processList;
    CCommandLines                 m_commandLines;
    CProcessGpuSampler            m_processGpus;
    CAppFinder                    m_appFinder;
    std::optional<Proc::SCpuStat> m_lastCpu;

    CHistory                      m_cpuHistory;
    CHistory                      m_memoryHistory;
    CHistory                      m_swapHistory;
    CHistory                      m_temperatureHistory;

    CDiskSampler                  m_disks;
    CNetworkSampler               m_network;
    CGpuSampler                   m_gpus;
    CBatterySampler               m_batteries;

    // when the last sample was taken, and when the disks' sensors were read
    std::optional<std::chrono::steady_clock::time_point> m_lastSample;
    std::optional<std::chrono::steady_clock::time_point> m_diskSensorsRead;
};
