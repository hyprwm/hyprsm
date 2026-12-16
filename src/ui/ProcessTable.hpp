#pragma once

#include "Heat.hpp"
#include "ProcessSort.hpp"

#include "../apps/Groups.hpp"
#include "../helpers/Memory.hpp"
#include "../proc/Users.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CContextMenu;
    class CContextMenuItem;
    class CNullElement;
    class CScrollAreaElement;
    class CTextElement;
    class IBackend;
    class IElement;
    class IWindow;
}

class CAppIcons;
class CProcessDetailsPanel;
class CProcessRow;

// groups of processes under a header that sorts them, that can be expanded into their processes. Only the rows that can be seen are laid out, there can be a lot of them
class CProcessTable {
  public:
    // the menu is opened on the window. With icons, groups have them, and processes that aren't in one
    CProcessTable(SP<Hyprtoolkit::IBackend> backend, WP<Hyprtoolkit::IWindow> window, SP<CAppIcons> icons = nullptr);
    ~CProcessTable();

    CProcessTable(const CProcessTable&) = delete;
    CProcessTable(CProcessTable&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // held back while its menu is open, so nothing moves
    void setGroups(std::vector<Apps::SProcessGroup>&& groups);

    // what's tinted is compared to it, it's set before the groups
    void setHeatScale(const UI::SHeatScale& scale);

    // in seconds, for how long processes have been running. It's set before the groups
    void setUptime(std::optional<double> uptime);

    // the rest are hidden
    void setColumns(const UI::CProcessColumns& columns);

    // a row that's picked, e.g. to act on from the keyboard. It's dropped when it's gone
    bool hasSelection() const;
    void clearSelection();

    // by that many rows, from the first or the last one when there's none. False if there's no row there
    bool moveSelection(int delta);

    // what a click on it does
    void activateSelection();

    // of the process, or of all of the group's
    std::vector<int32_t> selectedPids() const;

    // false if there were none open
    bool hideDetails();

    struct {
        // by the user, the other table drops its own
        Hyprutils::Signal::CSignalT<> selected;
    } m_events;

  private:
    // in the list: a group, a process, or a process' details. One that's alone isn't shown as a group
    struct SEntry {
        size_t                group = 0;
        std::optional<size_t> process;
        bool                  details = false;

        // where it is, and whether it's every other row
        double y       = 0;
        bool   striped = false;
    };

    SP<Hyprtoolkit::IElement> header();
    void                      sortBy(UI::eProcessColumn column);

    // with an arrow on the sorted one
    void updateHeader();

    // the same between samples, e.g. "g:bwrap" or "p:123"
    std::string           key(const SEntry& entry) const;
    std::optional<SEntry> findEntry(const std::string& key) const;

    // its process, or the processes in its group
    std::vector<int32_t> pidsOf(const SEntry& entry) const;

    // scrolled to
    void select(const std::string& key);

    void toggle(const std::string& groupKey);

    // only one is open at a time
    void toggleDetails(int32_t pid);

    // scrolled to, when they open
    void revealDetails();
    void updateDetails();

    // taken out of the list too, with all that's kept about it
    void closeDetails();

    // to end it, or all of the processes in it, on the cursor
    void openMenu(const std::string& key);

    // copying its command line, and opening where it is
    void addProcessItems(std::vector<SP<Hyprtoolkit::CContextMenuItem>>& items, int32_t pid);

    // sorted, with the rows that can be seen laid out
    void                                show();
    void                                layoutRows();

    WP<Hyprtoolkit::IBackend>           m_backend;
    WP<Hyprtoolkit::IWindow>            m_window;
    SP<CAppIcons>                       m_icons;

    SP<Hyprtoolkit::IElement>           m_layout;
    SP<Hyprtoolkit::CScrollAreaElement> m_scroll;

    // as tall as all of the rows
    SP<Hyprtoolkit::CNullElement>                                       m_content;
    SP<Hyprtoolkit::CContextMenu>                                       m_menu;

    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_headers;

    // what each of them is in, which is hidden with the column
    std::array<SP<Hyprtoolkit::IElement>, UI::PROCESS_COLUMN_COUNT> m_headerCells;
    UI::SProcessSort                                                m_sort;
    UI::CProcessColumns                                             m_columns = UI::defaultProcessColumns();

    // sorted, and what of them is shown
    std::vector<Apps::SProcessGroup> m_groups;
    std::vector<SEntry>              m_entries;

    // of the groups
    std::unordered_set<std::string> m_expanded;

    // by key
    std::optional<std::string> m_selected;

    // by key, of what's shown, so their texts don't have to be made again when they're scrolled to
    std::unordered_map<std::string, UP<CProcessRow>> m_rows;
    std::unordered_set<std::string>                  m_laidOut;

    // of the scroll area, the rows are laid out again when it changes
    double m_viewportHeight = 0;

    // of a process, under it
    std::optional<int32_t>   m_detailsPid;
    UP<CProcessDetailsPanel> m_detailsPanel;
    bool                     m_detailsLaidOut = false;

    // what came while the menu was open
    std::optional<std::vector<Apps::SProcessGroup>> m_pending;

    CUsers                                          m_users;
    UI::SHeatScale                                  m_heatScale;
    std::optional<double>                           m_uptime;

    Hyprutils::Signal::CHyprSignalListener          m_menuClosedListener;
};
