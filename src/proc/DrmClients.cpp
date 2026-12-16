#include "DrmClients.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <filesystem>
#include <format>
#include <unordered_set>

constexpr std::string_view ENGINE_PREFIX = "drm-engine-";

// e.g. 6647365632 for "6491568 KiB"
static std::optional<uint64_t> memory(const std::vector<std::string_view>& words) {
    if (words.size() < 2)
        return std::nullopt;

    const auto VALUE = Proc::number(words[1]);
    if (!VALUE)
        return std::nullopt;

    const auto UNIT = words.size() > 2 ? words[2] : std::string_view{};
    if (UNIT == "KiB")
        return *VALUE * 1024;
    if (UNIT == "MiB")
        return *VALUE * 1024 * 1024;
    if (UNIT == "GiB")
        return *VALUE * 1024 * 1024 * 1024;

    return VALUE;
}

std::optional<Proc::SDrmClient> Proc::parseDrmFdinfo(std::string_view fdinfo) {
    std::optional<uint64_t> id;
    SDrmClient              client;

    for (const auto& line : lines(fdinfo)) {
        const auto WORDS = words(line);
        if (WORDS.size() < 2 || !WORDS[0].ends_with(':'))
            continue;

        const auto KEY = WORDS[0].substr(0, WORDS[0].size() - 1);

        if (KEY == "drm-client-id")
            id = number(WORDS[1]);
        else if (KEY.starts_with(ENGINE_PREFIX) && WORDS.size() > 2 && WORDS[2] == "ns")
            client.engines[std::string{KEY.substr(ENGINE_PREFIX.size())}] = number(WORDS[1]).value_or(0);
        else if (KEY == "drm-total-vram" || KEY == "drm-memory-vram")
            client.vram = memory(WORDS).value_or(0);
    }

    if (!id)
        return std::nullopt;

    client.id = *id;
    return client;
}

std::vector<std::string> Proc::drmFds(int32_t pid) {
    std::vector<std::string> result;
    std::error_code          ec;

    for (const auto& fd : std::filesystem::directory_iterator(std::format("/proc/{}/fd", pid), ec)) {
        if (std::filesystem::read_symlink(fd.path(), ec).native().starts_with("/dev/dri/"))
            result.emplace_back(fd.path().filename().string());
    }

    return result;
}

std::vector<Proc::SDrmClient> Proc::readDrmClients(int32_t pid, const std::vector<std::string>& fds) {
    std::vector<SDrmClient>      result;
    std::unordered_set<uint64_t> seen;

    for (const auto& fd : fds) {
        auto client = parseDrmFdinfo(readFile(std::format("/proc/{}/fdinfo/{}", pid, fd)).value_or(""));

        // copies of one fd are the same client
        if (client && seen.emplace(client->id).second)
            result.emplace_back(std::move(*client));
    }

    return result;
}

double Proc::drmBusy(const std::unordered_map<std::string, uint64_t>& before, const std::unordered_map<std::string, uint64_t>& after, double elapsed) {
    if (elapsed <= 0)
        return 0;

    double busiest = 0;

    for (const auto& [engine, time] : after) {
        const auto IT = before.find(engine);
        if (IT == before.end() || time < IT->second)
            continue;

        busiest = std::max(busiest, sc<double>(time - IT->second) / (elapsed * 1'000'000'000));
    }

    return std::clamp(busiest, 0.0, 1.0);
}
