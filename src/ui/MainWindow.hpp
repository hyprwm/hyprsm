#pragma once

#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class IBackend;
    class IWindow;
}

// the one window there is
class CTabs;

class CMainWindow {
  public:
    CMainWindow(SP<Hyprtoolkit::IBackend> backend);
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

    struct {
        Hyprutils::Signal::CHyprSignalListener closeRequest;
    } m_listeners;
};
