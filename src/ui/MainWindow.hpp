#pragma once

#include "ProcessColumns.hpp"

#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CContextMenu;
    class IBackend;
    class IWindow;
}

class CAboutWindow;
class CProcessesPage;
class CSampler;
class CTabs;
class CUtilizationPage;

// the main one, with the pages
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

        // how often to sample, in ms
        Hyprutils::Signal::CSignalT<int> intervalPicked;
    } m_events;

  private:
    // on the cursor
    void openMenu();
    void showAbout();

    // in ms
    void                          pickInterval(int interval);

    WP<Hyprtoolkit::IBackend>     m_backend;
    SP<Hyprtoolkit::IWindow>      m_window;
    SP<Hyprtoolkit::CContextMenu> m_menu;
    UP<CAboutWindow>              m_about;
    bool                          m_showKernelThreads     = false;
    bool                          m_showVirtualInterfaces = false;
    UI::CProcessColumns           m_columns               = UI::defaultProcessColumns();

    // in ms
    int                  m_interval = 1000;
    UP<CTabs>            m_tabs;
    UP<CProcessesPage>   m_processesPage;
    UP<CUtilizationPage> m_utilizationPage;

    struct {
        Hyprutils::Signal::CHyprSignalListener closeRequest;
    } m_listeners;
};
