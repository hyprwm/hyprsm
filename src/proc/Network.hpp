#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Proc {
    // in bytes, since it came up
    struct SNetworkStat {
        std::string name;
        uint64_t    received = 0;
        uint64_t    sent     = 0;
    };

    struct SInterfaceInfo {
        std::string name;

        // there's hardware behind it, unlike e.g. a bridge, a VPN or docker's
        bool physical = false;
        bool wireless = false;
        bool up       = false;

        // in Mb/s, nothing if it's not known, e.g. on wireless
        std::optional<uint64_t>  speed;
        std::string              mac;
        std::vector<std::string> ipv4;
        std::vector<std::string> ipv6;
    };

    // every one in the contents of /proc/net/dev, besides loopback
    std::vector<SNetworkStat> parseNetworkStats(std::string_view netdev);
    std::vector<SNetworkStat> readNetworkStats();

    // with their addresses, besides loopback
    std::vector<SInterfaceInfo> readInterfaces();
}
