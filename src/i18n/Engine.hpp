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

        TXT_KEY_DETAILS_STATE,
        TXT_KEY_DETAILS_RUNNING_FOR,
        TXT_KEY_DETAILS_CPU_TIME,
        TXT_KEY_DETAILS_PRIORITY,
        TXT_KEY_DETAILS_NICE,
        TXT_KEY_DETAILS_POLICY,
        TXT_KEY_DETAILS_PARENT,
        TXT_KEY_DETAILS_PRIVATE_MEMORY,
        TXT_KEY_DETAILS_FILE_MEMORY,
        TXT_KEY_DETAILS_VIRTUAL_MEMORY,
        TXT_KEY_DETAILS_PEAK_MEMORY,
        TXT_KEY_DETAILS_READ,
        TXT_KEY_DETAILS_WRITTEN,
        TXT_KEY_DETAILS_OPEN_FILES,
        TXT_KEY_DETAILS_OOM_SCORE,
        TXT_KEY_DETAILS_SWITCHES,
        TXT_KEY_DETAILS_COMMAND,
        TXT_KEY_DETAILS_EXECUTABLE,
        TXT_KEY_DETAILS_DIRECTORY,
        TXT_KEY_STATE_RUNNING,
        TXT_KEY_STATE_SLEEPING,
        TXT_KEY_STATE_WAITING,
        TXT_KEY_STATE_ZOMBIE,
        TXT_KEY_STATE_STOPPED,
        TXT_KEY_STATE_IDLE,

        // not a key, how many there are
        TXT_KEY_COUNT,
    };

    void initEngine();

    // in the system's locale
    std::string localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});

    // e.g. "pl_PL"
    std::string localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});
};
