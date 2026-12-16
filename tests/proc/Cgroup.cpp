#include "proc/Cgroup.hpp"

#include <gtest/gtest.h>

#include <filesystem>

using namespace Proc;

TEST(Cgroup, path) {
    EXPECT_EQ(parseCgroupPath("0::/user.slice/user-1000.slice/session-2.scope\n"), "/user.slice/user-1000.slice/session-2.scope");

    // hybrid, v2 wins
    EXPECT_EQ(parseCgroupPath("12:pids:/user.slice\n1:name=systemd:/user.slice/old.scope\n0::/user.slice/new.scope\n"), "/user.slice/new.scope");

    // only v1
    EXPECT_EQ(parseCgroupPath("12:pids:/user.slice\n1:name=systemd:/system.slice/sshd.service\n"), "/system.slice/sshd.service");

    EXPECT_EQ(parseCgroupPath(""), "");
}

TEST(Cgroup, unit) {
    EXPECT_EQ(cgroupUnit("/system.slice/dbus-broker.service"), "dbus-broker.service");
    EXPECT_EQ(cgroupUnit("/user.slice/user-1000.slice/user@1000.service/app.slice/app-Hyprland-firefox@abc.scope"), "app-Hyprland-firefox@abc.scope");

    // somewhere under a service, e.g. one that's delegated
    EXPECT_EQ(cgroupUnit("/system.slice/docker.service/payload"), "docker.service");

    EXPECT_EQ(cgroupUnit("/"), "");
    EXPECT_EQ(cgroupUnit(""), "");
}

TEST(Cgroup, service) {
    EXPECT_EQ(cgroupService("/user.slice/user-1000.slice/user@1000.service/session.slice/pipewire.service"), "pipewire.service");
    EXPECT_EQ(cgroupService("/system.slice/system-getty.slice/getty@tty1.service"), "getty@tty1.service");

    // a scope in a service isn't the service's
    EXPECT_EQ(cgroupService("/user.slice/user-1000.slice/user@1000.service/app.slice/app-Hyprland-kitty@abc.scope"), "");
    EXPECT_EQ(cgroupService("/user.slice/user-1000.slice/user@1000.service/init.scope"), "");
    EXPECT_EQ(cgroupService("/init.scope"), "");
}

TEST(Cgroup, container) {
    const auto FLATPAK = cgroupContainer("/user.slice/user-1000.slice/user@1000.service/app.slice/app-flatpak-org.mozilla.firefox-12345.scope");
    ASSERT_TRUE(FLATPAK);
    EXPECT_EQ(FLATPAK->kind, CONTAINER_FLATPAK);
    EXPECT_EQ(FLATPAK->name, "org.mozilla.firefox");

    const auto PODMAN = cgroupContainer("/user.slice/user-1000.slice/user@1000.service/user.slice/libpod-0123456789abcdef0123.scope/container");
    ASSERT_TRUE(PODMAN);
    EXPECT_EQ(PODMAN->kind, CONTAINER_PODMAN);
    EXPECT_EQ(PODMAN->name, "0123456789ab");

    const auto DOCKER = cgroupContainer("/system.slice/docker-fedcba9876543210fedc.scope");
    ASSERT_TRUE(DOCKER);
    EXPECT_EQ(DOCKER->kind, CONTAINER_DOCKER);
    EXPECT_EQ(DOCKER->name, "fedcba987654");

    // conmon is outside of the container it watches
    EXPECT_FALSE(cgroupContainer("/user.slice/user-1000.slice/user@1000.service/user.slice/libpod-conmon-0123456789abcdef.scope"));
    EXPECT_FALSE(cgroupContainer("/system.slice/dbus-broker.service"));
}

TEST(Cgroup, readsItself) {
    // whatever it's in, it's somewhere
    EXPECT_FALSE(readCgroupPath(std::stoi(std::filesystem::read_symlink("/proc/self").string())).empty());
}
