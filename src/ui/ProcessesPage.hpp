#pragma once

#include "ProcessColumns.hpp"

#include "../helpers/Memory.hpp"
#include "../i18n/Engine.hpp"
#include "../proc/Users.hpp"

#include <string>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    namespace Input {
        struct SKeyboardKeyEvent;
    }

    class CColumnLayoutElement;
    class CTextElement;
    class CTextboxElement;
    class IBackend;
    class IElement;
    class IWindow;
}

class CProcessTable;

namespace UI {
    struct SHeatScale;
}
class CSampler;

// apps above, everything else under them. By name unless they're sorted otherwise
class CProcessesPage {
  public:
    // the menus are opened on the window
    CProcessesPage(SP<Hyprtoolkit::IBackend> backend, WP<Hyprtoolkit::IWindow> window, WP<CSampler> sampler);
    ~CProcessesPage();

    CProcessesPage(const CProcessesPage&) = delete;
    CProcessesPage(CProcessesPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // they're hidden at first, there's a lot of them
    void setShowKernelThreads(bool show);

    // to type into right away
    void focusSearch();

    // of both tables, the rest are hidden
    void setColumns(const UI::CProcessColumns& columns);

    // moving between the processes and acting on them. False if it's not one of ours
    bool handleKey(const Hyprtoolkit::Input::SKeyboardKeyEvent& event);

  private:
    // a title over a table, half of the page or the rest of it
    SP<Hyprtoolkit::IElement> half(const SP<Hyprtoolkit::CTextElement>& title, const UP<CProcessTable>& table, bool rest) const;
    void                      setTitle(const SP<Hyprtoolkit::CTextElement>& title, std::string& shown, I18n::eTextKeys key, size_t count);

    // from the latest sample
    void update();

    // across both tables, by a row
    void moveSelection(int delta);

    // closes what's open, then drops the selection, then the search. False if there was nothing
    bool                      escape();
    void                      setFilter(std::string&& filter);
    void                      clearSearch();
    UI::SHeatScale            heatScale() const;

    WP<Hyprtoolkit::IBackend> m_backend;
    WP<CSampler>              m_sampler;
    bool                      m_showKernelThreads = false;

    // what's searched for, everything is shown without it
    std::string                            m_filter;
    CUsers                                 m_users;

    SP<Hyprtoolkit::CColumnLayoutElement>  m_layout;
    SP<Hyprtoolkit::CTextboxElement>       m_search;

    SP<Hyprtoolkit::CTextElement>          m_appsTitle;
    UP<CProcessTable>                      m_apps;
    std::string                            m_appsShown;

    SP<Hyprtoolkit::CTextElement>          m_backgroundTitle;
    UP<CProcessTable>                      m_background;
    std::string                            m_backgroundShown;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
    Hyprutils::Signal::CHyprSignalListener m_appsSelectedListener;
    Hyprutils::Signal::CHyprSignalListener m_backgroundSelectedListener;
};
