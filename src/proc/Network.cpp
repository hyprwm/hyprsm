#include "Network.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <memory>

#include <hyprutils/string/String.hpp>

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <netinet/in.h>

constexpr std::string_view NET      = "/sys/class/net";
constexpr std::string_view LOOPBACK = "lo";

// after the name, the 1st received field, and the 1st sent one
constexpr size_t RECEIVED_WORD = 0;
constexpr size_t SENT_WORD     = 8;

// of /proc/net/wireless after the name: the link's quality, and the signal's level
constexpr size_t QUALITY_WORD = 1;
constexpr size_t LEVEL_WORD   = 2;

// what cfg80211 scales the quality to
constexpr double                MAX_QUALITY = 70;

std::vector<Proc::SNetworkStat> Proc::parseNetworkStats(std::string_view netdev) {
    std::vector<SNetworkStat> result;

    // e.g. "enp10s0: 12659509733 9474073 0 ...", the first two lines are headers without a ':' at the name
    for (const auto& line : lines(netdev)) {
        const auto COLON = line.find(':');
        if (COLON == std::string_view::npos)
            continue;

        const auto NAME  = Hyprutils::String::trim(line.substr(0, COLON));
        const auto WORDS = words(line.substr(COLON + 1));
        if (NAME.empty() || NAME == LOOPBACK || WORDS.size() <= SENT_WORD)
            continue;

        const auto RECEIVED = number(WORDS[RECEIVED_WORD]);
        const auto SENT     = number(WORDS[SENT_WORD]);
        if (!RECEIVED || !SENT)
            continue;

        result.emplace_back(SNetworkStat{.name = std::string{NAME}, .received = *RECEIVED, .sent = *SENT});
    }

    return result;
}

std::vector<Proc::SNetworkStat> Proc::readNetworkStats() {
    return parseNetworkStats(readFile("/proc/net/dev").value_or(""));
}

std::unordered_map<std::string, Proc::SSignal> Proc::parseWireless(std::string_view wireless) {
    std::unordered_map<std::string, SSignal> result;

    // e.g. "wlan0: 0000   54.  -56.  -256 ...", a '.' after one means it's new. The first two lines are headers with a '|' in place of a ':'
    for (const auto& line : lines(wireless)) {
        const auto COLON = line.find(':');
        if (COLON == std::string_view::npos)
            continue;

        const auto WORDS = words(line.substr(COLON + 1));
        if (WORDS.size() <= LEVEL_WORD)
            continue;

        const auto value = [](std::string_view word) {
            if (word.ends_with('.'))
                word.remove_suffix(1);

            return signedNumber(word);
        };

        const auto QUALITY = value(WORDS[QUALITY_WORD]);
        const auto LEVEL   = value(WORDS[LEVEL_WORD]);
        if (!QUALITY || !LEVEL)
            continue;

        result.emplace(Hyprutils::String::trim(line.substr(0, COLON)), SSignal{.quality = std::clamp(sc<double>(*QUALITY) / MAX_QUALITY, 0.0, 1.0), .level = *LEVEL});
    }

    return result;
}

static std::string trimmedFile(const std::filesystem::path& path) {
    return std::string{Hyprutils::String::trim(Proc::readFile(path).value_or(""))};
}

// of each interface, as text
static void readAddresses(std::vector<Proc::SInterfaceInfo>& interfaces) {
    ifaddrs* list = nullptr;
    if (getifaddrs(&list) != 0)
        return;

    const std::unique_ptr<ifaddrs, decltype(&freeifaddrs)> GUARD{list, &freeifaddrs};

    for (const auto* address = list; address; address = address->ifa_next) {
        if (!address->ifa_addr || !address->ifa_name)
            continue;

        const auto INTERFACE = std::ranges::find(interfaces, std::string_view{address->ifa_name}, &Proc::SInterfaceInfo::name);
        if (INTERFACE == interfaces.end())
            continue;

        std::array<char, INET6_ADDRSTRLEN> text   = {};
        const auto                         FAMILY = address->ifa_addr->sa_family;

        if (FAMILY == AF_INET && inet_ntop(AF_INET, &rc<const sockaddr_in*>(address->ifa_addr)->sin_addr, text.data(), text.size()))
            INTERFACE->ipv4.emplace_back(text.data());
        else if (FAMILY == AF_INET6 && inet_ntop(AF_INET6, &rc<const sockaddr_in6*>(address->ifa_addr)->sin6_addr, text.data(), text.size()))
            INTERFACE->ipv6.emplace_back(text.data());
    }
}

std::vector<Proc::SInterfaceInfo> Proc::readInterfaces() {
    std::vector<SInterfaceInfo> result;
    std::error_code             ec;

    for (const auto& entry : std::filesystem::directory_iterator(NET, ec)) {
        const auto NAME = entry.path().filename().string();
        if (NAME == LOOPBACK)
            continue;

        // it's -1 when it's down, or doesn't say
        const auto SPEED = signedNumber(trimmedFile(entry.path() / "speed"));

        result.emplace_back(SInterfaceInfo{
            .name     = NAME,
            .physical = std::filesystem::exists(entry.path() / "device", ec),
            .wireless = std::filesystem::exists(entry.path() / "wireless", ec),
            .up       = trimmedFile(entry.path() / "operstate") == "up",
            .speed    = SPEED && *SPEED > 0 ? std::optional{sc<uint64_t>(*SPEED)} : std::nullopt,
            .mac      = trimmedFile(entry.path() / "address"),
        });
    }

    readAddresses(result);

    const auto SIGNALS = parseWireless(readFile("/proc/net/wireless").value_or(""));
    for (auto& interface : result) {
        if (const auto IT = SIGNALS.find(interface.name); IT != SIGNALS.end())
            interface.signal = IT->second;
    }

    std::ranges::sort(result, {}, &SInterfaceInfo::name);
    return result;
}
