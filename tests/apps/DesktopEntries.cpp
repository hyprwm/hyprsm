#include "apps/DesktopEntries.hpp"

#include <gtest/gtest.h>

using namespace Apps;

TEST(DesktopEntries, parse) {
    const auto RESULT = parseDesktopEntry("org.kde.dolphin",
                                          "[Desktop Entry]\n"
                                          "Type=Application\n"
                                          "Name=Dolphin\n"
                                          "Name[pl]=Dolphin\n"
                                          "Exec=dolphin %u\n"
                                          "Icon=system-file-manager\n"
                                          "StartupWMClass=dolphin\n"
                                          "\n"
                                          "[Desktop Action new]\n"
                                          "Exec=dolphin --new-window\n"
                                          "Icon=window-new\n");
    ASSERT_TRUE(RESULT);

    EXPECT_EQ(RESULT->id, "org.kde.dolphin");
    EXPECT_EQ(RESULT->program, "dolphin");
    EXPECT_EQ(RESULT->icon, "system-file-manager");
    EXPECT_EQ(RESULT->windowClass, "dolphin");
}

TEST(DesktopEntries, notApps) {
    EXPECT_FALSE(parseDesktopEntry("a", "[Desktop Entry]\nType=Link\nIcon=a\n"));
    EXPECT_FALSE(parseDesktopEntry("a", "[Desktop Entry]\nType=Application\nHidden=true\n"));
}

TEST(DesktopEntries, execProgram) {
    EXPECT_EQ(execProgram("dolphin %u"), "dolphin");
    EXPECT_EQ(execProgram("/usr/bin/zen-beta --name zen"), "zen-beta");
    EXPECT_EQ(execProgram("env GDK_BACKEND=x11 FOO=1 \"/opt/My App/app\" %U"), "app");
    EXPECT_EQ(execProgram(""), "");
}

TEST(DesktopEntries, iconFor) {
    const std::vector<SDesktopEntry> ENTRIES = {
        {.id = "org.kde.dolphin", .program = "dolphin", .icon = "system-file-manager"},
        {.id = "com.discordapp.Discord", .program = "discord", .icon = "discord"},
        {.id = "steam", .program = "steam-launcher", .icon = "steam"},
        {.id = "zed", .program = "zeditor", .icon = "zed", .windowClass = "dev.zed.Zed"},
        {.id = "noicon", .program = "noicon"},
    };

    EXPECT_EQ(iconFor("dolphin", ENTRIES), "system-file-manager");
    EXPECT_EQ(iconFor("Discord", ENTRIES), "discord");
    EXPECT_EQ(iconFor("steam", ENTRIES), "steam");
    EXPECT_EQ(iconFor("dev.zed.zed", ENTRIES), "zed");

    EXPECT_EQ(iconFor("noicon", ENTRIES), std::nullopt);
    EXPECT_EQ(iconFor("bash", ENTRIES), std::nullopt);
}
