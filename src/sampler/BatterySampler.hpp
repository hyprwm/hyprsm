#pragma once

#include "History.hpp"

#include "../proc/Batteries.hpp"

#include <vector>

struct SBatterySample {
    Proc::SBattery battery;

    // 0 - 1
    CHistory chargeHistory = CHistory{DEFAULT_HISTORY_LENGTH};
};

// the system's batteries, and peripherals', they come and go
class CBatterySampler {
  public:
    void sample();

    // the system's first
    const std::vector<SBatterySample>& batteries() const;

  private:
    std::vector<SBatterySample> m_batteries;
};
