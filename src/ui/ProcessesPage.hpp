#pragma once

#include "ProcessSort.hpp"

#include "../helpers/Memory.hpp"
#include "../proc/Users.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CContextMenu;
    class CTextElement;
    class IBackend;
    class IElement;
    class IWindow;
}

class CProcessRow;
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
    SP<Hyprtoolkit::IElement> header();
    void                      sortBy(UI::eProcessColumn column);

    // to end it, on the cursor
    void openMenu(int32_t pid, const std::string& name);

    // with an arrow on the sorted one
    void updateHeader();

    // from the latest sample
    void                                                                update();

    WP<Hyprtoolkit::IBackend>                                           m_backend;
    WP<Hyprtoolkit::IWindow>                                            m_window;
    WP<CSampler>                                                        m_sampler;

    SP<Hyprtoolkit::CColumnLayoutElement>                               m_layout;
    SP<Hyprtoolkit::CColumnLayoutElement>                               m_list;
    SP<Hyprtoolkit::CContextMenu>                                       m_menu;

    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_headers;
    UI::SProcessSort                                                    m_sort;

    std::unordered_map<int32_t, UP<CProcessRow>>                        m_rows;

    // of the rows in the list, by pid
    std::vector<int32_t>                   m_order;

    CUsers                                 m_users;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
