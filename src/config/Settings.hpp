#pragma once

#include "../helpers/Memory.hpp"

#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace Config {
    // "key = value" lines, the rest is ignored
    std::map<std::string, std::string> parseSettings(std::string_view text);
    std::string                        serializeSettings(const std::map<std::string, std::string>& settings);

    // $XDG_STATE_HOME/hyprsm/settings, or in ~/.local/state
    std::filesystem::path defaultSettingsPath();
}

// what's remembered between runs, e.g. how the processes are sorted. Every change is saved right away
class CSettings {
  public:
    // what's there is read, nothing if there's nothing
    CSettings(std::filesystem::path path);

    std::optional<std::string> get(std::string_view key) const;
    bool                       getBool(std::string_view key, bool fallback) const;
    int                        getInt(std::string_view key, int fallback) const;

    void                       set(std::string_view key, std::string value);
    void                       setBool(std::string_view key, bool value);
    void                       setInt(std::string_view key, int value);

  private:
    void                               save() const;

    std::filesystem::path              m_path;
    std::map<std::string, std::string> m_values;
};

namespace Config {
    // the app's own, made on first use
    UP<CSettings>& settings();
}
