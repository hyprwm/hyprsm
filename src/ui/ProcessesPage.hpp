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

// every process, by name unless it's sorted otherwise
class CProcessesPage {
  public:
    // the menu is opened on the window
    CProcessesPage(SP<Hyprtoolkit::IBackend> backend, WP<Hyprtoolkit::IWindow> window, WP<CSampler> sampler);
    ~CProcessesPage();

    CProcessesPage(const CProcessesPage&) = delete;
    CProcessesPage(CProcessesPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // they're hidden at first, there's a lot of them
    void setShowKernelThreads(bool show);

  private:
    // from the latest sample
    void                                   update();

    WP<CSampler>                           m_sampler;
    bool                                   m_showKernelThreads = false;
    UP<CProcessTable>                      m_table;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
