#pragma once

#include "../helpers/Memory.hpp"

#include <functional>
#include <string>
#include <vector>

#include <hyprtoolkit/palette/Color.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CRectangleElement;
    class IBackend;
    class IElement;
}

// parts of a whole side by side, with what they are under them
class CCompositionBar {
  public:
    struct SPart {
        std::string                              name;
        std::function<Hyprtoolkit::CHyprColor()> color;
    };

    CCompositionBar(SP<Hyprtoolkit::IBackend> backend, std::vector<SPart> parts);
    ~CCompositionBar() = default;

    CCompositionBar(const CCompositionBar&) = delete;
    CCompositionBar(CCompositionBar&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // 0 - 1 of the whole, one for each part
    void set(const std::vector<double>& fractions);

  private:
    SP<Hyprtoolkit::CColumnLayoutElement>           m_layout;
    std::vector<SP<Hyprtoolkit::CRectangleElement>> m_segments;
    std::vector<double>                             m_fractions;
};
