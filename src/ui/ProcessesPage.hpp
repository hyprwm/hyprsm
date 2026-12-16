#pragma once

#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class IBackend;
    class IElement;
    class IWindow;
}

class CProcessTable;
class CSampler;

// every process, the busiest first unless it's sorted otherwise
class CProcessesPage {
  public:
    // the menu is opened on the window
    CProcessesPage(SP<Hyprtoolkit::IBackend> backend, WP<Hyprtoolkit::IWindow> window, WP<CSampler> sampler);
    ~CProcessesPage();

    CProcessesPage(const CProcessesPage&) = delete;
    CProcessesPage(CProcessesPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

  private:
    // from the latest sample
    void                                   update();

    WP<CSampler>                           m_sampler;
    UP<CProcessTable>                      m_table;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
