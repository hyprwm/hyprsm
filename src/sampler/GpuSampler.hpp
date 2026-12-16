#pragma once

#include "History.hpp"

#include "../proc/Gpu.hpp"
#include "../proc/Sensors.hpp"

#include <optional>
#include <vector>

// a gpu, with what its sensor says
struct SGpuSample {
    Proc::SGpu              gpu;

    std::optional<double>   temperature;
    std::optional<double>   power;
    std::optional<uint64_t> fan;

    // 0 - 1, how busy it is and how full its memory is
    CHistory busyHistory = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory vramHistory = CHistory{DEFAULT_HISTORY_LENGTH};
};

// the gpus, they don't really come and go, but they can
class CGpuSampler {
  public:
    // the sensors have their temperatures, power and fans
    void sample(const std::vector<Proc::SHwmon>& hwmons);

    // by name
    const std::vector<SGpuSample>& gpus() const;

  private:
    std::vector<SGpuSample> m_gpus;
};
