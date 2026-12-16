#pragma once

#include "ProcessSort.hpp"

#include "../helpers/Memory.hpp"
#include "../proc/ProcessList.hpp"
#include "../proc/Users.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CContextMenu;
    class CNullElement;
    class CScrollAreaElement;
    class CTextElement;
    class IBackend;
    class IElement;
    class IWindow;
}

class CProcessRow;

// processes under a header that sorts them. Only the rows that can be seen are laid out, there can be a lot of them
class CProcessTable {
  public:
    // the menu is opened on the window
    CProcessTable(SP<Hyprtoolkit::IBackend> backend, WP<Hyprtoolkit::IWindow> window);
    ~CProcessTable();

    CProcessTable(const CProcessTable&) = delete;
    CProcessTable(CProcessTable&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // held back while its menu is open, so nothing moves
    void setProcesses(std::vector<Proc::SProcessUsage>&& processes);

  private:
    SP<Hyprtoolkit::IElement> header();
    void                      sortBy(UI::eProcessColumn column);

    // with an arrow on the sorted one
    void updateHeader();

    // to end it, on the cursor
    void openMenu(int32_t pid, const std::string& name);

    // sorted, with the rows that can be seen laid out
    void                                show();
    void                                layoutRows();

    WP<Hyprtoolkit::IBackend>           m_backend;
    WP<Hyprtoolkit::IWindow>            m_window;

    SP<Hyprtoolkit::IElement>           m_layout;
    SP<Hyprtoolkit::CScrollAreaElement> m_scroll;

    // as tall as all of the rows
    SP<Hyprtoolkit::CNullElement>                                       m_content;
    SP<Hyprtoolkit::CContextMenu>                                       m_menu;

    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_headers;
    UI::SProcessSort                                                    m_sort;

    // sorted
    std::vector<Proc::SProcessUsage> m_processes;

    // by pid, of every process, so their texts don't have to be made again when they're scrolled to
    std::unordered_map<int32_t, UP<CProcessRow>> m_rows;
    std::unordered_set<int32_t>                  m_laidOut;

    // of the scroll area, the rows are laid out again when it changes
    double m_viewportHeight = 0;

    // what came while the menu was open
    std::optional<std::vector<Proc::SProcessUsage>> m_pending;

    CUsers                                          m_users;

    Hyprutils::Signal::CHyprSignalListener          m_menuClosedListener;
};
