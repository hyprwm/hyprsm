#include "Settings.hpp"

#include "../helpers/Logger.hpp"
#include "../proc/File.hpp"
#include "../proc/Parse.hpp"

#include <cstdlib>
#include <format>
#include <fstream>

#include <hyprutils/string/String.hpp>

std::map<std::string, std::string> Config::parseSettings(std::string_view text) {
    std::map<std::string, std::string> result;

    for (const auto& line : Proc::lines(text)) {
        const auto EQUALS = line.find('=');
        if (EQUALS == std::string_view::npos || line.starts_with('#'))
            continue;

        const auto KEY = Hyprutils::String::trim(line.substr(0, EQUALS));
        if (KEY.empty())
            continue;

        result[std::string{KEY}] = std::string{Hyprutils::String::trim(line.substr(EQUALS + 1))};
    }

    return result;
}

std::string Config::serializeSettings(const std::map<std::string, std::string>& settings) {
    std::string result = "# what hyprsm remembers, it's rewritten when something changes\n";

    for (const auto& [key, value] : settings) {
        result += std::format("{} = {}\n", key, value);
    }

    return result;
}

std::filesystem::path Config::defaultSettingsPath() {
    const auto* STATE = std::getenv("XDG_STATE_HOME");
    const auto* HOME  = std::getenv("HOME");

    if (STATE && *STATE)
        return std::filesystem::path{STATE} / "hyprsm/settings";

    return std::filesystem::path{HOME ? HOME : "/tmp"} / ".local/state/hyprsm/settings";
}

CSettings::CSettings(std::filesystem::path path) : m_path(std::move(path)), m_values(Config::parseSettings(Proc::readFile(m_path).value_or(""))) {
    ;
}

std::optional<std::string> CSettings::get(std::string_view key) const {
    const auto IT = m_values.find(std::string{key});
    return IT == m_values.end() ? std::nullopt : std::optional{IT->second};
}

bool CSettings::getBool(std::string_view key, bool fallback) const {
    const auto VALUE = get(key);
    return VALUE ? *VALUE == "true" : fallback;
}

int CSettings::getInt(std::string_view key, int fallback) const {
    const auto VALUE = get(key);
    if (!VALUE)
        return fallback;

    return sc<int>(Proc::signedNumber(*VALUE).value_or(fallback));
}

void CSettings::set(std::string_view key, std::string value) {
    m_values[std::string{key}] = std::move(value);
    save();
}

void CSettings::setBool(std::string_view key, bool value) {
    set(key, value ? "true" : "false");
}

void CSettings::setInt(std::string_view key, int value) {
    set(key, std::to_string(value));
}

void CSettings::save() const {
    std::error_code ec;
    std::filesystem::create_directories(m_path.parent_path(), ec);

    std::ofstream file(m_path, std::ios::trunc);
    if (!file) {
        g_logger->log(LOG_WARN, "Couldn't save the settings to {}", m_path.string());
        return;
    }

    file << Config::serializeSettings(m_values);
}

UP<CSettings>& Config::settings() {
    static auto settings = makeUnique<CSettings>(defaultSettingsPath());
    return settings;
}
