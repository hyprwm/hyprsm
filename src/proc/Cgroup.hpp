#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace Proc {
    //NOLINTNEXTLINE
    enum eContainerKind : uint8_t {
        CONTAINER_FLATPAK = 0,
        CONTAINER_PODMAN,
        CONTAINER_DOCKER,
    };

    struct SContainer {
        eContainerKind kind = CONTAINER_FLATPAK;

        // e.g. "org.mozilla.firefox" of flatpak's, or the start of the id of podman's and docker's
        std::string name;
    };

    // e.g. "/user.slice/user-1000.slice/session-2.scope" of the contents of /proc/<pid>/cgroup, of cgroup v2 or of systemd's v1 hierarchy. Empty if there's none
    std::string parseCgroupPath(std::string_view cgroup);

    // the deepest systemd unit in it, e.g. "pipewire.service" or "app-Hyprland-firefox@123.scope". Empty if there's none
    std::string cgroupUnit(std::string_view path);

    // that unit, only if it's a service
    std::string cgroupService(std::string_view path);

    // guessed from what podman, docker and flatpak call their scopes
    std::optional<SContainer> cgroupContainer(std::string_view path);

    // empty if it's gone
    std::string readCgroupPath(int32_t pid);
}
