#include "DesktopEntries.hpp"

#include "../proc/File.hpp"
#include "../proc/Parse.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <ranges>
#include <unordered_set>

#include <hyprutils/string/String.hpp>

static bool sameText(std::string_view a, std::string_view b) {
    return std::ranges::equal(a, b, [](unsigned char x, unsigned char y) { return std::tolower(x) == std::tolower(y); });
}

std::optional<Apps::SDesktopEntry> Apps::parseDesktopEntry(std::string_view id, std::string_view contents) {
    SDesktopEntry entry   = {.id = std::string{id}};
    bool          inEntry = false;

    for (const auto& line : Proc::lines(contents)) {
        if (line.starts_with('[')) {
            inEntry = line == "[Desktop Entry]";
            continue;
        }

        const auto EQUALS = line.find('=');
        if (!inEntry || EQUALS == std::string_view::npos)
            continue;

        // without the localized ones, e.g. "Name[pl]"
        const auto KEY   = Hyprutils::String::trim(line.substr(0, EQUALS));
        const auto VALUE = std::string{Hyprutils::String::trim(line.substr(EQUALS + 1))};

        if (KEY == "Type" && VALUE != "Application")
            return std::nullopt;

        if (KEY == "Hidden" && VALUE == "true")
            return std::nullopt;

        if (KEY == "Exec")
            entry.program = execProgram(VALUE);
        else if (KEY == "Icon")
            entry.icon = VALUE;
        else if (KEY == "StartupWMClass")
            entry.windowClass = VALUE;
    }

    return entry;
}

// the first word of it, which can be quoted, and what's after it
static std::pair<std::string_view, std::string_view> firstWord(std::string_view text) {
    if (text.starts_with('"')) {
        const auto END = text.find('"', 1);
        if (END == std::string_view::npos)
            return {text.substr(1), {}};

        return {text.substr(1, END - 1), text.substr(END + 1)};
    }

    const auto END = text.find_first_of(" \t");
    if (END == std::string_view::npos)
        return {text, {}};

    return {text.substr(0, END), text.substr(END)};
}

std::string Apps::execProgram(std::string_view exec) {
    for (auto rest = Hyprutils::String::trim(exec); !rest.empty();) {
        const auto [WORD, AFTER] = firstWord(rest);
        rest                     = Hyprutils::String::trim(AFTER);

        // what comes before it, e.g. "env FOO=1"
        if (WORD == "env" || WORD.contains('='))
            continue;

        const auto SLASH = WORD.rfind('/');
        return std::string{SLASH == std::string_view::npos ? WORD : WORD.substr(SLASH + 1)};
    }

    return "";
}

std::optional<std::string> Apps::iconFor(std::string_view processName, const std::vector<SDesktopEntry>& entries) {
    // e.g. "dolphin" in "org.kde.dolphin"
    const auto idName = [](std::string_view id) {
        const auto DOT = id.rfind('.');
        return DOT == std::string_view::npos ? id : id.substr(DOT + 1);
    };

    // the program is the surest, the window class the least
    const std::vector<std::function<bool(const SDesktopEntry&)>> MATCHES = {
        [&processName](const auto& entry) { return sameText(entry.program, processName); },
        [&processName](const auto& entry) { return sameText(entry.id, processName); },
        [&processName, &idName](const auto& entry) { return sameText(idName(entry.id), processName); },
        [&processName](const auto& entry) { return sameText(entry.windowClass, processName); },
    };

    for (const auto& matches : MATCHES) {
        const auto IT = std::ranges::find_if(entries, [&matches](const auto& entry) { return !entry.icon.empty() && matches(entry); });
        if (IT != entries.end())
            return IT->icon;
    }

    return std::nullopt;
}

// where the apps are, the ones that win first
static std::vector<std::filesystem::path> applicationDirectories() {
    std::vector<std::filesystem::path> result;

    const auto*                        DATA_HOME = std::getenv("XDG_DATA_HOME");
    const auto*                        HOME      = std::getenv("HOME");

    if (DATA_HOME && *DATA_HOME)
        result.emplace_back(std::filesystem::path{DATA_HOME} / "applications");
    else if (HOME)
        result.emplace_back(std::filesystem::path{HOME} / ".local/share/applications");

    const auto* DATA_DIRS = std::getenv("XDG_DATA_DIRS");
    const auto  DIRS      = DATA_DIRS && *DATA_DIRS ? std::string_view{DATA_DIRS} : std::string_view{"/usr/local/share:/usr/share"};

    for (const auto DIR : std::views::split(DIRS, ':')) {
        if (!DIR.empty())
            result.emplace_back(std::filesystem::path{std::string_view{DIR}} / "applications");
    }

    return result;
}

std::vector<Apps::SDesktopEntry> Apps::readDesktopEntries() {
    std::vector<SDesktopEntry>      result;
    std::unordered_set<std::string> seen;

    for (const auto& directory : applicationDirectories()) {
        std::error_code ec;

        for (const auto& file : std::filesystem::recursive_directory_iterator(directory, ec)) {
            if (file.path().extension() != ".desktop")
                continue;

            // ones in a subdirectory are e.g. "kde-dolphin" for "kde/dolphin.desktop"
            auto id = file.path().lexically_relative(directory).replace_extension().string();
            std::ranges::replace(id, '/', '-');

            if (!seen.emplace(id).second)
                continue;

            const auto CONTENTS = Proc::readFile(file.path());
            if (!CONTENTS)
                continue;

            if (auto entry = parseDesktopEntry(id, *CONTENTS); entry)
                result.emplace_back(std::move(*entry));
        }
    }

    return result;
}
