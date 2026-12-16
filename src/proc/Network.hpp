#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace Proc {
    // in bytes, since it came up
    struct SNetworkStat {
        std::string name;
        uint64_t    received = 0;
        uint64_t    sent     = 0;
    };

    // of a wireless one
    struct SSignal {
        // 0 - 1
        double quality = 0;

        // in dBm
        int64_t level = 0;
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

        // only of wireless ones that are connected
        std::optional<SSignal> signal;
    };

    // every one in the contents of /proc/net/dev, besides loopback
    std::vector<SNetworkStat> parseNetworkStats(std::string_view netdev);
    std::vector<SNetworkStat> readNetworkStats();

    // by name, of the contents of /proc/net/wireless
    std::unordered_map<std::string, SSignal> parseWireless(std::string_view wireless);

    // with their addresses, besides loopback
    std::vector<SInterfaceInfo> readInterfaces();
}
