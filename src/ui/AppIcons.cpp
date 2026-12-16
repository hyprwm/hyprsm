#include "AppIcons.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/system/Icons.hpp>

using namespace Hyprtoolkit;

CAppIcons::CAppIcons(SP<IBackend> backend) : m_backend(backend), m_entries(Apps::readDesktopEntries()) {
    ;
}

SP<SAppIcon> CAppIcons::icon(const std::string& processName) {
    if (const auto IT = m_icons.find(processName); IT != m_icons.end())
        return IT->second;

    return m_icons.emplace(processName, lookUp(processName)).first->second;
}

SP<SAppIcon> CAppIcons::lookUp(const std::string& processName) const {
    const auto ICONS = m_backend->systemIcons();

    if (const auto NAME = Apps::iconFor(processName, m_entries); NAME) {
        if (NAME->starts_with('/'))
            return makeShared<SAppIcon>(SAppIcon{.path = *NAME});

        if (auto icon = ICONS->lookupIcon(*NAME); icon && icon->exists())
            return makeShared<SAppIcon>(SAppIcon{.system = std::move(icon)});
    }

    // plenty of apps' icons are just named after them
    if (auto icon = ICONS->lookupIcon(processName); icon && icon->exists())
        return makeShared<SAppIcon>(SAppIcon{.system = std::move(icon)});

    return nullptr;
}
