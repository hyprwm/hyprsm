#pragma once

#include "../helpers/Memory.hpp"

#include <array>
#include <optional>
#include <string>

namespace Hyprtoolkit {
    class CRectangleElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

namespace Proc {
    struct SContainer;
    struct SProcessDetails;
}

class CStats;

namespace UI {
    // e.g. "Sleeping (S)"
    std::string processState(char state);

    // e.g. "SCHED_FIFO", they're known by those
    std::string schedulingPolicy(uint32_t policy);

    // e.g. "Flatpak (org.mozilla.firefox)"
    std::string containerName(const Proc::SContainer& container);

}

// all that's known about a process, under its row
class CProcessDetailsPanel {
  public:
    CProcessDetailsPanel(SP<Hyprtoolkit::IBackend> backend);
    ~CProcessDetailsPanel();

    CProcessDetailsPanel(const CProcessDetailsPanel&) = delete;
    CProcessDetailsPanel(CProcessDetailsPanel&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // with how long the system's been up, for how long it's been running
    void update(const Proc::SProcessDetails& details, std::optional<double> uptime);

    // in the list it's absolutely positioned in
    void setPosition(double y);

    // known without laying it out, so the list knows where everything is
    double height() const;

  private:
    void                                         setLine(size_t index, std::string&& text);

    SP<Hyprtoolkit::CRectangleElement>           m_background;
    UP<CStats>                                   m_stats;

    std::array<SP<Hyprtoolkit::CTextElement>, 5> m_lines;
    std::array<std::string, 5>                   m_shownLines;
    std::optional<double>                        m_y;
    double                                       m_height = 0;
};
