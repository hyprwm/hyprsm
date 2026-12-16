#pragma once

#include "../helpers/Memory.hpp"

#include <array>
#include <optional>
#include <string>
#include <vector>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CRectangleElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

namespace Proc {
    struct SConnection;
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

    // e.g. "TCP 192.168.1.5:51234 → 140.82.112.4:443 · Established"
    std::string connectionText(const Proc::SConnection& connection);

    // of how many connections are listed, the rest are summed up
    constexpr size_t MAX_CONNECTIONS = 8;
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
    void setLine(size_t index, std::string&& text);

    // with a title, and how many more there are. Nothing if there are none, or they can't be known
    void                                         setConnections(const std::optional<std::vector<Proc::SConnection>>& connections);
    void                                         setHeight(double height);

    SP<Hyprtoolkit::CRectangleElement>           m_background;
    UP<CStats>                                   m_stats;

    std::array<SP<Hyprtoolkit::CTextElement>, 5> m_lines;
    std::array<std::string, 5>                   m_shownLines;
    // the title, the connections, and how many more there are, every one as tall
    SP<Hyprtoolkit::CColumnLayoutElement>                              m_connections;
    std::array<SP<Hyprtoolkit::IElement>, UI::MAX_CONNECTIONS + 2>     m_connectionRows;
    std::array<SP<Hyprtoolkit::CTextElement>, UI::MAX_CONNECTIONS + 2> m_connectionTexts;
    std::array<std::string, UI::MAX_CONNECTIONS + 2>                   m_shownConnections;

    std::optional<double>                                              m_y;
    double                                                             m_height = 0;
};
