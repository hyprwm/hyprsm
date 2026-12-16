#include "SystemReader.hpp"

#include "../helpers/Memory.hpp"

constexpr auto DISK_SENSORS_EVERY = std::chrono::seconds{5};

// 0 - 1, nothing out of nothing
static double fraction(uint64_t part, uint64_t whole) {
    if (whole == 0)
        return 0;

    return sc<double>(part) / sc<double>(whole);
}

CSystemReader::CSystemReader() :
    m_cpuInfo(Proc::readCpuInfo()), m_cpuHistory(DEFAULT_HISTORY_LENGTH), m_memoryHistory(DEFAULT_HISTORY_LENGTH), m_swapHistory(DEFAULT_HISTORY_LENGTH),
    m_temperatureHistory(DEFAULT_HISTORY_LENGTH) {
    ;
}

void CSystemReader::sample() {
    // rates are of the time that really passed, timers can be late
    const auto                  NOW     = std::chrono::steady_clock::now();
    const std::optional<double> ELAPSED = m_lastSample ? std::optional{std::chrono::duration<double>(NOW - *m_lastSample).count()} : std::nullopt;
    m_lastSample                        = NOW;

    const auto CPU = Proc::readCpuStat();

    auto       processes = Proc::readProcesses();

    m_latest.threads = 0;
    for (const auto& process : processes) {
        m_latest.threads += process.threads;
    }

    // what each process ran is compared to what all of the cores ran
    m_latest.processes = m_processList.update(std::move(processes), CPU ? CPU->all.total : 0, ELAPSED);
    m_commandLines.fill(m_latest.processes);
    sampleProcessGpus(ELAPSED);
    m_latest.apps   = m_appFinder.find();
    m_latest.uptime = Proc::readUptime();

    sampleCpu(CPU);
    sampleMemory();

    m_latest.cpuPressure    = Proc::readPressure("cpu");
    m_latest.memoryPressure = Proc::readPressure("memory");
    m_latest.ioPressure     = Proc::readPressure("io");

    // the disks' change slowly, and asking them is slow
    const auto READ_DISK_SENSORS = !m_diskSensorsRead || NOW - *m_diskSensorsRead >= DISK_SENSORS_EVERY;
    if (READ_DISK_SENSORS)
        m_diskSensorsRead = NOW;

    auto hwmons             = Proc::readHwmons(READ_DISK_SENSORS);
    m_latest.hwmons         = READ_DISK_SENSORS ? std::move(hwmons) : Proc::withDiskHwmons(std::move(hwmons), m_latest.hwmons);
    m_latest.cpuTemperature = Proc::cpuTemperature(m_latest.hwmons);

    if (const auto HOTTEST = Proc::hottestTemperature(m_latest.hwmons); HOTTEST)
        m_temperatureHistory.push(*HOTTEST);

    m_disks.sample(ELAPSED, m_latest.hwmons);
    m_network.sample(ELAPSED);
    m_gpus.sample(m_latest.hwmons);
    m_batteries.sample();
}

void CSystemReader::sampleProcessGpus(std::optional<double> elapsed) {
    std::vector<int32_t> pids;
    pids.reserve(m_latest.processes.size());

    for (const auto& process : m_latest.processes) {
        pids.emplace_back(process.pid);
    }

    const auto GPUS = m_processGpus.sample(pids, elapsed);

    for (auto& process : m_latest.processes) {
        const auto IT = GPUS.find(process.pid);
        if (IT == GPUS.end())
            continue;

        process.gpu       = IT->second.busy;
        process.gpuMemory = IT->second.memory;
    }
}

void CSystemReader::sampleCpu(const std::optional<Proc::SCpuStat>& cpu) {
    m_latest.cpuSpeed = Proc::readCpuSpeed();
    m_latest.cores.assign(cpu ? cpu->cores.size() : 0, 0.0);

    // the first one has nothing to compare to, and cores can go offline
    if (cpu && m_lastCpu && m_lastCpu->cores.size() == cpu->cores.size()) {
        for (size_t i = 0; i < cpu->cores.size(); ++i) {
            m_latest.cores[i] = Proc::cpuUsage(m_lastCpu->cores[i], cpu->cores[i]);
        }

        m_cpuHistory.push(Proc::cpuUsage(m_lastCpu->all, cpu->all));
    }

    m_lastCpu = cpu;
}

void CSystemReader::sampleMemory() {
    m_latest.memory = Proc::readMemInfo();
    m_latest.zram   = Proc::readZram();

    if (!m_latest.memory)
        return;

    const auto& MEMORY = *m_latest.memory;

    m_memoryHistory.push(fraction(MEMORY.total - MEMORY.available, MEMORY.total));
    m_swapHistory.push(fraction(MEMORY.swapTotal - MEMORY.swapFree, MEMORY.swapTotal));
}

void CSystemReader::resetHistory() {
    m_cpuHistory         = CHistory{DEFAULT_HISTORY_LENGTH};
    m_memoryHistory      = CHistory{DEFAULT_HISTORY_LENGTH};
    m_swapHistory        = CHistory{DEFAULT_HISTORY_LENGTH};
    m_temperatureHistory = CHistory{DEFAULT_HISTORY_LENGTH};

    // they keep histories of their own
    m_disks     = CDiskSampler{};
    m_network   = CNetworkSampler{};
    m_gpus      = CGpuSampler{};
    m_batteries = CBatterySampler{};
}

SSnapshot CSystemReader::snapshot() const {
    return SSnapshot{
        .sample             = m_latest,
        .cpuHistory         = m_cpuHistory,
        .memoryHistory      = m_memoryHistory,
        .swapHistory        = m_swapHistory,
        .temperatureHistory = m_temperatureHistory,
        .disks              = m_disks.disks(),
        .interfaces         = m_network.interfaces(),
        .gpus               = m_gpus.gpus(),
        .batteries          = m_batteries.batteries(),
    };
}

const Proc::SCpuInfo& CSystemReader::cpuInfo() const {
    return m_cpuInfo;
}
