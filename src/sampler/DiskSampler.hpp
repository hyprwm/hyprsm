#pragma once

#include "History.hpp"

#include "../proc/Disks.hpp"
#include "../proc/Sensors.hpp"

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// what a disk did between two reads of it
struct SDiskRates {
    // in bytes a second
    double read  = 0;
    double write = 0;

    // 0 - 1 of the time, it was doing anything
    double active = 0;

    // in ms, on average, of what it did. Nothing if it did nothing
    std::optional<double> responseTime;
};

// a disk, with how busy it is
struct SDiskSample {
    Proc::SDiskInfo       info;
    SDiskRates            rates;
    std::optional<double> temperature;

    // 0 - 1, and in bytes a second
    CHistory activeHistory = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory readHistory   = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory writeHistory  = CHistory{DEFAULT_HISTORY_LENGTH};
};

namespace Sampling {
    // elapsed is in seconds
    SDiskRates diskRates(const Proc::SDiskStat& before, const Proc::SDiskStat& after, double elapsed);
}

// the physical disks, they come and go
class CDiskSampler {
  public:
    // seconds since the last time, nothing the first time. The sensors have their temperatures
    void sample(std::optional<double> elapsed, const std::vector<Proc::SHwmon>& hwmons);

    // by name
    const std::vector<SDiskSample>& disks() const;

  private:
    std::unordered_map<std::string, Proc::SDiskStat> m_last;
    std::vector<SDiskSample>                         m_disks;
};
