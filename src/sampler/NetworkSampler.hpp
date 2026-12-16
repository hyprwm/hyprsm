#pragma once

#include "History.hpp"

#include "../proc/Network.hpp"

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// an interface, with how much goes through it
struct SInterfaceSample {
    Proc::SInterfaceInfo info;

    // in bytes, since it came up
    uint64_t totalReceived = 0;
    uint64_t totalSent     = 0;

    // in bytes a second
    double   receiveRate = 0;
    double   sendRate    = 0;

    CHistory receiveHistory = CHistory{DEFAULT_HISTORY_LENGTH};
    CHistory sendHistory    = CHistory{DEFAULT_HISTORY_LENGTH};
};

namespace Sampling {
    // in bytes a second, elapsed is in seconds. Counters that went backwards were reset
    double rate(uint64_t before, uint64_t after, double elapsed);
}

// the network interfaces, they come and go
class CNetworkSampler {
  public:
    // seconds since the last time, nothing the first time
    void sample(std::optional<double> elapsed);

    // by name
    const std::vector<SInterfaceSample>& interfaces() const;

  private:
    std::unordered_map<std::string, Proc::SNetworkStat> m_last;
    std::vector<SInterfaceSample>                       m_interfaces;
};
