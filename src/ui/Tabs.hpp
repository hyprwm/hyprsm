#pragma once

#include "../helpers/Memory.hpp"

#include <optional>
#include <string>
#include <vector>

namespace Hyprtoolkit {
    class CButtonElement;
    class CColumnLayoutElement;
    class CNullElement;
    class CRowLayoutElement;
    class IBackend;
    class IElement;
}

// buttons along the top, with the page of the picked one under them
class CTabs {
  public:
    CTabs(SP<Hyprtoolkit::IBackend> backend);
    ~CTabs() = default;

    CTabs(const CTabs&) = delete;
    CTabs(CTabs&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // the first one is shown
    void add(std::string&& name, SP<Hyprtoolkit::IElement> page);
    void show(size_t index);

    // nothing before one's added
    std::optional<size_t> shown() const;

  private:
    struct STab {
        SP<Hyprtoolkit::CButtonElement> button;
        SP<Hyprtoolkit::IElement>       page;
    };

    SP<Hyprtoolkit::CColumnLayoutElement> m_layout;
    SP<Hyprtoolkit::CRowLayoutElement>    m_bar;
    SP<Hyprtoolkit::CNullElement>         m_area;

    std::vector<STab>                     m_tabs;
    std::optional<size_t>                 m_shown;
};
