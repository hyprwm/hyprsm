#pragma once

#include "../helpers/Memory.hpp"

#include <functional>
#include <string>

namespace Hyprtoolkit {
    class CRectangleElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

class CGraph;
class CHistory;

// on the side of the utilization page: a small graph, with what it's of next to it
class CDeviceButton {
  public:
    CDeviceButton(SP<Hyprtoolkit::IBackend> backend, std::string&& title, std::function<void()>&& onClick);
    ~CDeviceButton();

    CDeviceButton(const CDeviceButton&) = delete;
    CDeviceButton(CDeviceButton&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    void                      setSubtitle(std::string&& subtitle);
    void                      setHistory(const CHistory& history);
    void                      setSelected(bool selected);

  private:
    SP<Hyprtoolkit::CRectangleElement> m_background;
    SP<Hyprtoolkit::CTextElement>      m_subtitle;
    UP<CGraph>                         m_graph;

    std::string                        m_shownSubtitle;
    bool                               m_selected = false;
    bool                               m_hovered  = false;
};
