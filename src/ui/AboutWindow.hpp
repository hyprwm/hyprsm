#pragma once

#include "../helpers/Memory.hpp"

#include <string>

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class IBackend;
    class IWindow;
}

// what hyprsm is, and what it's built from
class CAboutWindow {
  public:
    CAboutWindow(SP<Hyprtoolkit::IBackend> backend);
    ~CAboutWindow();

    CAboutWindow(const CAboutWindow&) = delete;
    CAboutWindow(CAboutWindow&&)      = delete;

    // false if there is no window
    bool open();

    struct {
        // by the close button or the compositor
        Hyprutils::Signal::CSignalT<> closed;
    } m_events;

  private:
    void                                   addLine(const SP<Hyprtoolkit::CColumnLayoutElement>& layout, std::string&& text, bool dim) const;

    WP<Hyprtoolkit::IBackend>              m_backend;
    SP<Hyprtoolkit::IWindow>               m_window;

    Hyprutils::Signal::CHyprSignalListener m_closeRequestListener;
};
