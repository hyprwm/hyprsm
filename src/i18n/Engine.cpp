#include "Engine.hpp"

static Hyprutils::I18n::CI18nEngine engine;
static std::string                  engineLocale;

// keep the locales in the same order, with the keys in the order of the enum
void I18n::initEngine() {
    engine.setFallbackLocale("en_US");
    engineLocale = engine.getSystemLocale().locale();

    // en_US (English)
    engine.registerEntry("en_US", TXT_KEY_TITLE, "System Monitor");

    // pl_PL (Polish)
    engine.registerEntry("pl_PL", TXT_KEY_TITLE, "Monitor systemu");

    // ja_JP (Japanese)
    engine.registerEntry("ja_JP", TXT_KEY_TITLE, "システムモニター");
}

std::string I18n::localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(engineLocale, key, vars);
}

std::string I18n::localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(locale, key, vars);
}
