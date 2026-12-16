#pragma once

#include "../proc/DrmClients.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

struct SProcessGpu {
    // 0 - 1, of its busiest engine
    double busy = 0;

    // of the gpu's own memory, in bytes
    uint64_t memory = 0;
};

// what processes do with gpus. Which of their fds are gpus' is only looked for now and then, it takes looking at every one of them
class CProcessGpuSampler {
  public:
    // of the processes that use one, by pid. Only ours can be looked into. Elapsed is seconds since the last time
    std::unordered_map<int32_t, SProcessGpu> sample(const std::vector<int32_t>& pids, std::optional<double> elapsed);

  private:
    std::unordered_map<int32_t, std::vector<std::string>> m_fds;
    size_t                                                m_sinceLookingForFds = 0;

    // of the last time, by client
    std::unordered_map<uint64_t, std::unordered_map<std::string, uint64_t>> m_engines;
};
