#pragma once

#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class IBackend;
    class IWindow;
}

// the one window there is
class CProcessesPage;
class CSampler;
class CTabs;
class CUtilizationPage;

class CMainWindow {
  public:
    CMainWindow(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CMainWindow();

    CMainWindow(const CMainWindow&) = delete;
    CMainWindow(CMainWindow&&)      = delete;

    // false if there is no window
    bool open();

    struct {
        // the user wants out
        Hyprutils::Signal::CSignalT<> closed;
    } m_events;

  private:
    SP<Hyprtoolkit::IWindow> m_window;
    UP<CTabs>                m_tabs;
    UP<CProcessesPage>       m_processesPage;
    UP<CUtilizationPage>     m_utilizationPage;

    struct {
        Hyprutils::Signal::CHyprSignalListener closeRequest;
    } m_listeners;
};
