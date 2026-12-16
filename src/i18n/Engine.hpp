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

        TXT_KEY_COLUMN_NAME,
        TXT_KEY_COLUMN_PID,
        TXT_KEY_COLUMN_USER,
        TXT_KEY_COLUMN_CPU,
        TXT_KEY_COLUMN_MEMORY,

        TXT_KEY_MENU_END,
        TXT_KEY_MENU_KILL,

        TXT_KEY_UTILIZATION_CPU,
        TXT_KEY_UTILIZATION_CORE,
        TXT_KEY_UTILIZATION_MEMORY,
        TXT_KEY_UTILIZATION_SWAP,
        TXT_KEY_UTILIZATION_USED,

        TXT_KEY_MENU_ABOUT,
        TXT_KEY_ABOUT_VERSION,
        TXT_KEY_ABOUT_COMMIT,
        TXT_KEY_ABOUT_BUILT_AGAINST,
        TXT_KEY_ABOUT_COMPILER,
        TXT_KEY_CLOSE,

        TXT_KEY_MENU_SHOW_KERNEL,
        TXT_KEY_MENU_HIDE_KERNEL,

        TXT_KEY_APPS,
        TXT_KEY_BACKGROUND_PROCESSES,

        TXT_KEY_STAT_UTILIZATION,
        TXT_KEY_STAT_SPEED,
        TXT_KEY_STAT_MAX_SPEED,
        TXT_KEY_STAT_PROCESSES,
        TXT_KEY_STAT_THREADS,
        TXT_KEY_STAT_UPTIME,
        TXT_KEY_STAT_CORES,
        TXT_KEY_STAT_LOGICAL_PROCESSORS,
        TXT_KEY_STAT_CACHE,

        TXT_KEY_STAT_IN_USE,
        TXT_KEY_STAT_AVAILABLE,
        TXT_KEY_STAT_COMMITTED,
        TXT_KEY_STAT_CACHED,
        TXT_KEY_STAT_MODIFIED,
        TXT_KEY_STAT_SHARED,
        TXT_KEY_STAT_KERNEL_RECLAIMABLE,
        TXT_KEY_STAT_KERNEL_UNRECLAIMABLE,
        TXT_KEY_STAT_FREE,

        TXT_KEY_GRAPH_UTILIZATION,
        TXT_KEY_GRAPH_MEMORY,
        TXT_KEY_GRAPH_SWAP,
        TXT_KEY_GRAPH_SECONDS,

        // not a key, how many there are
        TXT_KEY_COUNT,
    };

    void initEngine();

    // in the system's locale
    std::string localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});

    // e.g. "pl_PL"
    std::string localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});
};
