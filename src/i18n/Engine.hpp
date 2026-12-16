#pragma once

#include <cstdint>
#include <string>
#include <hyprutils/i18n/I18nEngine.hpp>

namespace I18n {
    //NOLINTNEXTLINE
    enum eTextKeys : uint64_t {
        TXT_KEY_TITLE = 0,

        TXT_KEY_TAB_PROCESSES,
        TXT_KEY_TAB_UTILIZATION,

        // not a key, how many there are
        TXT_KEY_COUNT,
    };

    void initEngine();

    // in the system's locale
    std::string localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});

    // e.g. "pl_PL"
    std::string localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});
};
