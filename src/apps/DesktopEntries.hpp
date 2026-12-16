#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Apps {
    // what an app's .desktop file says, the parts that tell which process it's for
    struct SDesktopEntry {
        // of the file, e.g. "org.kde.dolphin"
        std::string id;

        // the program it runs, e.g. "dolphin"
        std::string program;

        std::string icon;
        std::string windowClass;
    };

    // its [Desktop Entry]. Nothing if it's not an app, or it's hidden
    std::optional<SDesktopEntry> parseDesktopEntry(std::string_view id, std::string_view contents);

    // e.g. "dolphin" for "env FOO=1 /usr/bin/dolphin %U"
    std::string execProgram(std::string_view exec);

    // of the entry a process is for, by its program, id, or window class. Regardless of the case
    std::optional<std::string> iconFor(std::string_view processName, const std::vector<SDesktopEntry>& entries);

    // of every app in $XDG_DATA_HOME and $XDG_DATA_DIRS. The first one of an id wins
    std::vector<SDesktopEntry> readDesktopEntries();
}
