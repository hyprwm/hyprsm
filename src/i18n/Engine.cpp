#include "Engine.hpp"

static Hyprutils::I18n::CI18nEngine engine;
static std::string                  engineLocale;

// keep the locales in the same order, with the keys in the order of the enum
void I18n::initEngine() {
    engine.setFallbackLocale("en_US");
    engineLocale = engine.getSystemLocale().locale();

    // en_US (English)
    engine.registerEntry("en_US", TXT_KEY_TITLE, "System Monitor");

    engine.registerEntry("en_US", TXT_KEY_TAB_PROCESSES, "Processes");
    engine.registerEntry("en_US", TXT_KEY_TAB_UTILIZATION, "Utilization");

    engine.registerEntry("en_US", TXT_KEY_COLUMN_NAME, "Name");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_PID, "PID");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_USER, "User");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_CPU, "CPU");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_MEMORY, "Memory");

    engine.registerEntry("en_US", TXT_KEY_MENU_END, "End {name}");
    engine.registerEntry("en_US", TXT_KEY_MENU_KILL, "Kill {name}");

    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_CPU, "CPU");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_CORE, "Core {index}");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_MEMORY, "Memory");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_SWAP, "Swap");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_USED, "{used} of {total}");

    engine.registerEntry("en_US", TXT_KEY_MENU_ABOUT, "About");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_VERSION, "Version {version}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_COMMIT, "Commit {commit} from {date}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_BUILT_AGAINST, "Built against {libraries}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_COMPILER, "Compiled with {compiler}");
    engine.registerEntry("en_US", TXT_KEY_CLOSE, "Close");

    engine.registerEntry("en_US", TXT_KEY_MENU_SHOW_KERNEL, "Show kernel threads");
    engine.registerEntry("en_US", TXT_KEY_MENU_HIDE_KERNEL, "Hide kernel threads");

    engine.registerEntry("en_US", TXT_KEY_APPS, "Apps ({count})");
    engine.registerEntry("en_US", TXT_KEY_BACKGROUND_PROCESSES, "Background processes ({count})");

    engine.registerEntry("en_US", TXT_KEY_STAT_UTILIZATION, "Utilization");
    engine.registerEntry("en_US", TXT_KEY_STAT_SPEED, "Speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_MAX_SPEED, "Max speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_PROCESSES, "Processes");
    engine.registerEntry("en_US", TXT_KEY_STAT_THREADS, "Threads");
    engine.registerEntry("en_US", TXT_KEY_STAT_UPTIME, "Up time");
    engine.registerEntry("en_US", TXT_KEY_STAT_CORES, "Cores");
    engine.registerEntry("en_US", TXT_KEY_STAT_LOGICAL_PROCESSORS, "Logical processors");
    engine.registerEntry("en_US", TXT_KEY_STAT_CACHE, "L{level} cache");

    engine.registerEntry("en_US", TXT_KEY_STAT_IN_USE, "In use");
    engine.registerEntry("en_US", TXT_KEY_STAT_AVAILABLE, "Available");
    engine.registerEntry("en_US", TXT_KEY_STAT_COMMITTED, "Committed");
    engine.registerEntry("en_US", TXT_KEY_STAT_CACHED, "Cached");
    engine.registerEntry("en_US", TXT_KEY_STAT_MODIFIED, "Modified");
    engine.registerEntry("en_US", TXT_KEY_STAT_SHARED, "Shared");
    engine.registerEntry("en_US", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "Kernel, reclaimable");
    engine.registerEntry("en_US", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "Kernel, unreclaimable");
    engine.registerEntry("en_US", TXT_KEY_STAT_FREE, "Free");

    engine.registerEntry("en_US", TXT_KEY_GRAPH_UTILIZATION, "% Utilization");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_MEMORY, "Memory usage");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_SWAP, "Swap usage");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_SECONDS, "{seconds} seconds");

    // pl_PL (Polish)
    engine.registerEntry("pl_PL", TXT_KEY_TITLE, "Monitor systemu");

    engine.registerEntry("pl_PL", TXT_KEY_TAB_PROCESSES, "Procesy");
    engine.registerEntry("pl_PL", TXT_KEY_TAB_UTILIZATION, "Wykorzystanie");

    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_NAME, "Nazwa");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_USER, "Użytkownik");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_MEMORY, "Pamięć");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_END, "Zakończ {name}");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_KILL, "Zabij {name}");

    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_CPU, "Procesor");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_CORE, "Rdzeń {index}");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_MEMORY, "Pamięć");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_SWAP, "Pamięć wymiany");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_USED, "{used} z {total}");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_ABOUT, "O programie");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_VERSION, "Wersja {version}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_COMMIT, "Commit {commit} z {date}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_BUILT_AGAINST, "Zbudowano z {libraries}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_COMPILER, "Skompilowano przez {compiler}");
    engine.registerEntry("pl_PL", TXT_KEY_CLOSE, "Zamknij");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_SHOW_KERNEL, "Pokaż wątki jądra");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_HIDE_KERNEL, "Ukryj wątki jądra");

    engine.registerEntry("pl_PL", TXT_KEY_APPS, "Aplikacje ({count})");
    engine.registerEntry("pl_PL", TXT_KEY_BACKGROUND_PROCESSES, "Procesy w tle ({count})");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_UTILIZATION, "Wykorzystanie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_SPEED, "Szybkość");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_MAX_SPEED, "Maks. szybkość");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_PROCESSES, "Procesy");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_THREADS, "Wątki");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_UPTIME, "Czas pracy");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CORES, "Rdzenie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_LOGICAL_PROCESSORS, "Procesory logiczne");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CACHE, "Pamięć podręczna L{level}");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_IN_USE, "W użyciu");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_AVAILABLE, "Dostępna");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_COMMITTED, "Przydzielona");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CACHED, "W pamięci podręcznej");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_MODIFIED, "Zmodyfikowana");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_SHARED, "Współdzielona");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "Jądro, do odzyskania");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "Jądro, nie do odzyskania");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_FREE, "Wolna");

    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_UTILIZATION, "% wykorzystania");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_MEMORY, "Użycie pamięci");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_SWAP, "Użycie pamięci wymiany");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_SECONDS, "{seconds} sekund");

    // ja_JP (Japanese)
    engine.registerEntry("ja_JP", TXT_KEY_TITLE, "システムモニター");

    engine.registerEntry("ja_JP", TXT_KEY_TAB_PROCESSES, "プロセス");
    engine.registerEntry("ja_JP", TXT_KEY_TAB_UTILIZATION, "使用状況");

    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_NAME, "名前");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_USER, "ユーザー");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_MEMORY, "メモリ");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_END, "{name} を終了");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_KILL, "{name} を強制終了");

    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_CORE, "コア {index}");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_MEMORY, "メモリ");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_SWAP, "スワップ");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_USED, "{used} / {total}");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_ABOUT, "このアプリについて");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_VERSION, "バージョン {version}");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_COMMIT, "コミット {commit}（{date}）");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_BUILT_AGAINST, "{libraries} でビルド");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_COMPILER, "{compiler} でコンパイル");
    engine.registerEntry("ja_JP", TXT_KEY_CLOSE, "閉じる");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_SHOW_KERNEL, "カーネルスレッドを表示");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_HIDE_KERNEL, "カーネルスレッドを隠す");

    engine.registerEntry("ja_JP", TXT_KEY_APPS, "アプリ（{count}）");
    engine.registerEntry("ja_JP", TXT_KEY_BACKGROUND_PROCESSES, "バックグラウンドプロセス（{count}）");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_UTILIZATION, "使用率");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_SPEED, "速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_MAX_SPEED, "最大速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_PROCESSES, "プロセス");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_THREADS, "スレッド");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_UPTIME, "稼働時間");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CORES, "コア");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_LOGICAL_PROCESSORS, "論理プロセッサ");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CACHE, "L{level} キャッシュ");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_IN_USE, "使用中");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_AVAILABLE, "利用可能");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_COMMITTED, "コミット済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CACHED, "キャッシュ済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_MODIFIED, "変更済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_SHARED, "共有");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "カーネル（回収可能）");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "カーネル（回収不可）");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_FREE, "空き");

    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_UTILIZATION, "使用率 (%)");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_MEMORY, "メモリ使用量");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_SWAP, "スワップ使用量");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_SECONDS, "{seconds} 秒");
}

std::string I18n::localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(engineLocale, key, vars);
}

std::string I18n::localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(locale, key, vars);
}
