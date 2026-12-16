#include "Cgroup.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include <algorithm>
#include <array>
#include <format>
#include <ranges>
#include <vector>

constexpr std::array<std::string_view, 3> UNIT_SUFFIXES = {".service", ".scope", ".slice"};
constexpr std::string_view                SERVICE       = ".service";
constexpr std::string_view                SCOPE         = ".scope";

// of v2, and of systemd's hierarchy in v1
constexpr std::string_view V2_PREFIX      = "0::";
constexpr std::string_view SYSTEMD_MARKER = ":name=systemd:";

// containers are told apart by the start of their ids
constexpr size_t SHORT_ID_LENGTH = 12;

// e.g. flatpak's scope ends with "-<pid>.scope"
static std::string_view withoutNumberSuffix(std::string_view name) {
    const auto DASH = name.rfind('-');
    if (DASH == std::string_view::npos || !Proc::number(name.substr(DASH + 1)))
        return name;

    return name.substr(0, DASH);
}

static std::vector<std::string_view> components(std::string_view path) {
    std::vector<std::string_view> result;

    for (const auto& part : path | std::views::split('/')) {
        if (!part.empty())
            result.emplace_back(part.begin(), part.end());
    }

    return result;
}

std::string Proc::parseCgroupPath(std::string_view cgroup) {
    std::string_view systemd;

    for (const auto& line : lines(cgroup)) {
        if (line.starts_with(V2_PREFIX))
            return std::string{line.substr(V2_PREFIX.size())};

        if (const auto AT = line.find(SYSTEMD_MARKER); AT != std::string_view::npos)
            systemd = line.substr(AT + SYSTEMD_MARKER.size());
    }

    return std::string{systemd};
}

std::string Proc::cgroupUnit(std::string_view path) {
    for (const auto& part : components(path) | std::views::reverse) {
        if (std::ranges::any_of(UNIT_SUFFIXES, [part](std::string_view suffix) { return part.ends_with(suffix); }))
            return std::string{part};
    }

    return "";
}

std::string Proc::cgroupService(std::string_view path) {
    auto unit = cgroupUnit(path);
    return unit.ends_with(SERVICE) ? unit : std::string{};
}

std::optional<Proc::SContainer> Proc::cgroupContainer(std::string_view path) {
    // e.g. "app-flatpak-org.mozilla.firefox-12345.scope", "libpod-<id>.scope" and "docker-<id>.scope"
    const auto scoped = [](std::string_view part, std::string_view prefix) -> std::optional<std::string_view> {
        if (!part.starts_with(prefix) || !part.ends_with(SCOPE))
            return std::nullopt;

        return part.substr(prefix.size(), part.size() - prefix.size() - SCOPE.size());
    };

    for (const auto& part : components(path)) {
        if (const auto APP = scoped(part, "app-flatpak-"); APP)
            return SContainer{.kind = CONTAINER_FLATPAK, .name = std::string{withoutNumberSuffix(*APP)}};

        // conmon watches a container from outside of it
        if (part.starts_with("libpod-conmon-"))
            continue;

        if (const auto ID = scoped(part, "libpod-"); ID)
            return SContainer{.kind = CONTAINER_PODMAN, .name = std::string{ID->substr(0, SHORT_ID_LENGTH)}};

        if (const auto ID = scoped(part, "docker-"); ID)
            return SContainer{.kind = CONTAINER_DOCKER, .name = std::string{ID->substr(0, SHORT_ID_LENGTH)}};
    }

    return std::nullopt;
}

std::string Proc::readCgroupPath(int32_t pid) {
    return parseCgroupPath(readFile(std::format("/proc/{}/cgroup", pid)).value_or(""));
}
