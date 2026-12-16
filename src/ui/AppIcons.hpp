#pragma once

#include "../apps/DesktopEntries.hpp"
#include "../helpers/Memory.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace Hyprtoolkit {
    class IBackend;
    class ISystemIconDescription;
}

// one of the icon theme, or a file an app points to
struct SAppIcon {
    SP<Hyprtoolkit::ISystemIconDescription> system;
    std::string                             path;
};

// apps' icons, from their desktop entries or the icon theme. Each looked up once
class CAppIcons {
  public:
    CAppIcons(SP<Hyprtoolkit::IBackend> backend);

    // nothing if there's none, the same one for the same name
    SP<SAppIcon> icon(const std::string& processName);

  private:
    SP<SAppIcon>                                  lookUp(const std::string& processName) const;

    WP<Hyprtoolkit::IBackend>                     m_backend;
    std::vector<Apps::SDesktopEntry>              m_entries;
    std::unordered_map<std::string, SP<SAppIcon>> m_icons;
};
