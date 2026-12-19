#include "ProcessTable.hpp"
#include "AppIcons.hpp"
#include "ProcessColumns.hpp"
#include "ProcessDetailsPanel.hpp"
#include "ProcessRow.hpp"

#include "../i18n/Engine.hpp"
#include "../proc/CpuInfo.hpp"
#include "../proc/File.hpp"
#include "../proc/ProcessDetails.hpp"
#include "../proc/Signal.hpp"

#include <algorithm>
#include <filesystem>
#include <format>
#include <iterator>
#include <utility>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/BackendServices.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>
#include <hyprtoolkit/window/ContextMenu.hpp>
#include <hyprtoolkit/window/Window.hpp>

#include <hyprutils/os/Process.hpp>

using namespace Hyprtoolkit;

constexpr double HEADER_HEIGHT = 24;

// of hyprtoolkit's scroll areas
constexpr double SCROLLBAR_WIDTH = 6;

// the name is the process', or the group's
static SP<CContextMenuItem> menuItem(I18n::eTextKeys key, const std::string& name, std::function<void()>&& action) {
    return CContextMenuItemBuilder::begin()->name(I18n::localize(key, {{"name", name}}))->onActivated([action = std::move(action)](SP<CContextMenuItem>) { action(); })->commence();
}

CProcessTable::CProcessTable(SP<IBackend> backend, WP<IWindow> window, SP<CAppIcons> icons) : m_backend(backend), m_window(window), m_icons(std::move(icons)) {
    // whatever the layout it's in leaves
    const auto LAYOUT = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})->commence();
    LAYOUT->setGrow(true);
    m_layout = LAYOUT;

    m_scroll = CScrollAreaBuilder::begin()
                   ->scrollY(true)
                   ->showScrollbar(true)
                   ->onScrolled([this](SP<CScrollAreaElement>, const Hyprutils::Math::Vector2D&) { layoutRows(); })
                   ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})
                   ->commence();
    m_scroll->setGrow(true);

    // rows that come into view when it's resized
    m_scroll->setRepositioned([this] {
        if (m_scroll->size().y == m_viewportHeight)
            return;

        m_viewportHeight = m_scroll->size().y;
        layoutRows();
    });

    m_content = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})->commence();
    m_menu    = CContextMenuBuilder::begin()->commence();

    // not from the menu's own handler
    m_menuClosedListener = m_menu->m_events.closed.listen([this] {
        m_backend->addIdle([this] {
            if (m_pending)
                setGroups(*std::exchange(m_pending, std::nullopt));
        });
    });

    m_scroll->addChild(m_content);
    LAYOUT->addChild(header());
    LAYOUT->addChild(m_scroll);
}

CProcessTable::~CProcessTable() = default;

SP<IElement> CProcessTable::element() const {
    return m_layout;
}

SP<IElement> CProcessTable::header() {
    const auto WEAK = m_backend;
    const auto ROW  = CRowLayoutBuilder::begin()->gap(UI::PROCESS_COLUMN_GAP)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {0.0, 1.0}})->commence();
    ROW->setMargin(UI::PROCESS_ROW_PADDING);
    ROW->setGrow(true);

    for (size_t i = 0; i < UI::PROCESS_COLUMN_COUNT; ++i) {
        const auto COLUMN = sc<UI::eProcessColumn>(i);

        m_headers[i] = CTextBuilder::begin()
                           ->markup(false)
                           ->async(false)
                           ->color([WEAK] { return WEAK->getPalette()->m_colors.text.darken(0.3F); })
                           ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                           ->noEllipsize(true)
                           ->commence();

        const auto CELL = UI::processCell(COLUMN, m_headers[i]);
        CELL->setVisible(m_columns.test(i));
        CELL->setReceivesMouse(true);
        CELL->setPointerShape(HT_POINTER_POINTER);
        CELL->setMouseButton([this, COLUMN](Input::eMouseButton button, bool down) {
            if (button == Input::MOUSE_BUTTON_LEFT && down)
                sortBy(COLUMN);
        });

        m_headerCells[i] = CELL;
        ROW->addChild(CELL);
    }

    updateHeader();

    // the rows are narrower by the scrollbar, the columns would be off
    const auto HEADER = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, HEADER_HEIGHT}})->commence();
    HEADER->addChild(ROW);
    HEADER->addChild(CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SCROLLBAR_WIDTH, 1.0}})->commence());

    return HEADER;
}

void CProcessTable::sortBy(UI::eProcessColumn column) {
    m_sort = UI::nextSort(m_sort, column);

    updateHeader();
    show();
}

void CProcessTable::updateHeader() {
    for (size_t i = 0; i < UI::PROCESS_COLUMN_COUNT; ++i) {
        const auto ARROW = i == m_sort.column ? (m_sort.descending ? " ↓" : " ↑") : "";
        m_headers[i]->setText(UI::processColumnTitle(sc<UI::eProcessColumn>(i)) + ARROW);
    }
}

std::string CProcessTable::key(const SEntry& entry) const {
    const auto& GROUP = m_groups[entry.group];

    if (entry.details && entry.process)
        return std::format("d:{}", GROUP.processes[*entry.process].pid);

    if (entry.process)
        return std::format("p:{}", GROUP.processes[*entry.process].pid);

    return "g:" + GROUP.key;
}

std::optional<CProcessTable::SEntry> CProcessTable::findEntry(const std::string& key) const {
    const auto IT = std::ranges::find_if(m_entries, [this, &key](const auto& entry) { return this->key(entry) == key; });
    return IT == m_entries.end() ? std::nullopt : std::optional{*IT};
}

std::vector<int32_t> CProcessTable::pidsOf(const SEntry& entry) const {
    const auto& GROUP = m_groups[entry.group];

    if (entry.process)
        return {GROUP.processes[*entry.process].pid};

    std::vector<int32_t> pids;
    std::ranges::transform(GROUP.processes, std::back_inserter(pids), &Proc::SProcessUsage::pid);
    return pids;
}

bool CProcessTable::hasSelection() const {
    return m_selected.has_value();
}

void CProcessTable::clearSelection() {
    if (!m_selected)
        return;

    m_selected.reset();
    layoutRows();
}

void CProcessTable::select(const std::string& key) {
    const auto ENTRY = findEntry(key);
    if (!ENTRY)
        return;

    m_selected = key;
    m_scroll->ensureVisible(Hyprutils::Math::CBox{0.0, ENTRY->y, 1.0, UI::PROCESS_ROW_HEIGHT});
    layoutRows();

    m_events.selected.emit();
}

bool CProcessTable::moveSelection(int delta) {
    // the details can't be picked
    std::vector<std::string> rows;
    for (const auto& entry : m_entries) {
        if (!entry.details)
            rows.emplace_back(key(entry));
    }

    if (rows.empty())
        return false;

    const auto CURRENT = m_selected ? std::ranges::find(rows, *m_selected) : rows.end();
    if (CURRENT == rows.end()) {
        select(delta > 0 ? rows.front() : rows.back());
        return true;
    }

    const auto NEXT = std::distance(rows.begin(), CURRENT) + delta;
    if (NEXT < 0 || NEXT >= std::ssize(rows))
        return false;

    select(rows[NEXT]);
    return true;
}

void CProcessTable::activateSelection() {
    const auto ENTRY = m_selected ? findEntry(*m_selected) : std::nullopt;
    if (!ENTRY)
        return;

    const auto& GROUP = m_groups[ENTRY->group];

    // a group opens, a process shows what it's doing
    if (ENTRY->process)
        toggleDetails(GROUP.processes[*ENTRY->process].pid);
    else
        toggle("g:" + GROUP.key);
}

std::vector<int32_t> CProcessTable::selectedPids() const {
    const auto ENTRY = m_selected ? findEntry(*m_selected) : std::nullopt;
    return ENTRY ? pidsOf(*ENTRY) : std::vector<int32_t>{};
}

bool CProcessTable::hideDetails() {
    if (!m_detailsPid)
        return false;

    closeDetails();
    show();
    return true;
}

void CProcessTable::toggle(const std::string& groupKey) {
    if (!m_expanded.erase(groupKey))
        m_expanded.emplace(groupKey);

    show();
}

void CProcessTable::toggleDetails(int32_t pid) {
    const auto OPENING = m_detailsPid != pid;

    closeDetails();

    if (OPENING) {
        m_detailsPid = pid;
        updateDetails();
    }

    show();

    if (OPENING)
        revealDetails();
}

void CProcessTable::revealDetails() {
    const auto DETAILS = std::ranges::find_if(m_entries, &SEntry::details);
    if (DETAILS == m_entries.end())
        return;

    // with the row they're of, right above them
    m_scroll->ensureVisible(Hyprutils::Math::CBox{0.0, DETAILS->y - UI::PROCESS_ROW_HEIGHT, 1.0, UI::PROCESS_ROW_HEIGHT + m_detailsPanel->height()});
}

void CProcessTable::closeDetails() {
    // the list still has it otherwise
    if (m_detailsLaidOut)
        m_content->removeChild(m_detailsPanel->element());

    m_detailsPid.reset();
    m_detailsPanel.reset();
    m_detailsLaidOut = false;
}

void CProcessTable::updateDetails() {
    if (!m_detailsPid)
        return;

    const auto DETAILS = Proc::readProcessDetails(*m_detailsPid);
    if (!DETAILS)
        return;

    if (!m_detailsPanel)
        m_detailsPanel = makeUnique<CProcessDetailsPanel>(m_backend.lock());

    m_detailsPanel->update(*DETAILS, Proc::readUptime());
}

// the same thing to each of them
static std::function<void()> forEach(std::vector<int32_t> pids, bool (*action)(int32_t)) {
    return [pids = std::move(pids), action] {
        for (const auto PID : pids) {
            action(PID);
        }
    };
}

// niceness steps
constexpr int PRIORITY_STEP = 5;

void          CProcessTable::openMenu(const std::string& key) {
    const auto ENTRY = findEntry(key);
    if (!ENTRY)
        return;

    const auto& GROUP   = m_groups[ENTRY->group];
    const auto& PROCESS = ENTRY->process ? GROUP.processes[*ENTRY->process] : GROUP.summary;
    const auto  PIDS    = pidsOf(*ENTRY);

    // a group is stopped when its first one is
    const auto                        STOPPED = (ENTRY->process ? PROCESS.state : GROUP.processes.front().state) == 'T';

    std::vector<SP<CContextMenuItem>> items = {
        menuItem(I18n::TXT_KEY_MENU_END, PROCESS.name, forEach(PIDS, &Proc::terminate)),
        menuItem(I18n::TXT_KEY_MENU_KILL, PROCESS.name, forEach(PIDS, &Proc::kill)),
        CContextMenuItem::separator(),
        menuItem(STOPPED ? I18n::TXT_KEY_MENU_RESUME : I18n::TXT_KEY_MENU_SUSPEND, PROCESS.name, forEach(PIDS, STOPPED ? &Proc::resume : &Proc::suspend)),
        menuItem(I18n::TXT_KEY_MENU_RAISE_PRIORITY, "",
                 [PIDS] {
                     for (const auto PID : PIDS) {
                         Proc::changePriority(PID, PRIORITY_STEP);
                     }
                 }),
        menuItem(I18n::TXT_KEY_MENU_LOWER_PRIORITY, "",
                 [PIDS] {
                     for (const auto PID : PIDS) {
                         Proc::changePriority(PID, -PRIORITY_STEP);
                     }
                 }),
    };

    // of one process, as long as it can be looked into
    if (ENTRY->process)
        addProcessItems(items, PROCESS.pid);

    m_menu->rebuild()->items(std::move(items))->commence();

    const auto WINDOW = m_window.lock();
    m_menu->open(WINDOW, WINDOW->cursorPos());
}

void CProcessTable::addProcessItems(std::vector<SP<CContextMenuItem>>& items, int32_t pid) {
    const auto      COMMAND = Proc::parseCommandLine(Proc::readFile(std::format("/proc/{}/cmdline", pid)).value_or(""));

    std::error_code ec;
    const auto      EXECUTABLE = std::filesystem::read_symlink(std::format("/proc/{}/exe", pid), ec);

    if (COMMAND.empty() && EXECUTABLE.empty())
        return;

    items.emplace_back(CContextMenuItem::separator());

    if (!COMMAND.empty()) {
        items.emplace_back(menuItem(I18n::TXT_KEY_MENU_COPY_COMMAND, "", [backend = m_backend, COMMAND] {
            if (const auto BACKEND = backend.lock(); BACKEND)
                BACKEND->clipboard()->setText(COMMAND);
        }));
    }

    if (!EXECUTABLE.empty()) {
        items.emplace_back(menuItem(I18n::TXT_KEY_MENU_OPEN_LOCATION, "", [folder = EXECUTABLE.parent_path().string()] {
            // it's the file manager's, it's not waited for
            Hyprutils::OS::CProcess opener{"xdg-open", {folder}};
            opener.runAsync();
        }));
    }
}

void CProcessTable::setHeatScale(const UI::SHeatScale& scale) {
    m_heatScale = scale;
}

void CProcessTable::setUptime(std::optional<double> uptime) {
    m_uptime = uptime;
}

void CProcessTable::setColumns(const UI::CProcessColumns& columns) {
    m_columns = columns;

    for (size_t i = 0; i < m_headerCells.size(); ++i) {
        m_headerCells[i]->setVisible(m_columns.test(i));
    }

    for (const auto& [_, row] : m_rows) {
        row->setColumns(m_columns);
    }

    // what's newly shown is filled in
    layoutRows();
}

void CProcessTable::setGroups(std::vector<Apps::SProcessGroup>&& groups) {
    // what the menu is for would move away from under it
    if (m_menu->isOpen()) {
        m_pending = std::move(groups);
        return;
    }

    m_groups = std::move(groups);

    updateDetails();
    show();
}

void CProcessTable::show() {
    UI::sortGroups(m_groups, m_sort, m_users);

    m_entries.clear();

    // a process, and its details if they're open
    const auto addProcess = [this](size_t group, size_t process) {
        m_entries.emplace_back(SEntry{.group = group, .process = process});

        if (m_detailsPid == m_groups[group].processes[process].pid && m_detailsPanel)
            m_entries.emplace_back(SEntry{.group = group, .process = process, .details = true});
    };

    for (size_t i = 0; i < m_groups.size(); ++i) {
        const auto& GROUP = m_groups[i];

        if (GROUP.processes.size() == 1) {
            addProcess(i, 0);
            continue;
        }

        m_entries.emplace_back(SEntry{.group = i});

        if (!m_expanded.contains("g:" + GROUP.key))
            continue;

        for (size_t process = 0; process < GROUP.processes.size(); ++process) {
            addProcess(i, process);
        }
    }

    // the one the details are of is gone, or collapsed
    if (m_detailsPanel && std::ranges::none_of(m_entries, &SEntry::details))
        closeDetails();

    // where they are, only rows are striped
    double y    = 0;
    size_t rows = 0;

    for (auto& entry : m_entries) {
        entry.y = y;
        y += entry.details ? m_detailsPanel->height() : UI::PROCESS_ROW_HEIGHT;

        if (!entry.details)
            entry.striped = rows++ % 2 == 1;
    }

    // the rows of what isn't shown anymore go with it
    std::unordered_set<std::string> keys;
    for (const auto& entry : m_entries) {
        keys.emplace(key(entry));
    }

    // e.g. it ended, or its group was collapsed
    if (m_selected && !keys.contains(*m_selected))
        m_selected.reset();

    std::erase_if(m_rows, [this, &keys](const auto& pair) {
        if (keys.contains(pair.first))
            return false;

        if (m_laidOut.erase(pair.first))
            m_content->removeChild(pair.second->element());

        return true;
    });

    m_content->rebuild()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, y}})->commence();

    layoutRows();
}

void CProcessTable::layoutRows() {
    const auto TOP    = m_scroll->getCurrentScroll().y;
    const auto BOTTOM = TOP + m_scroll->size().y;

    // the first one that ends below the top
    auto first = std::ranges::upper_bound(m_entries, TOP, {}, &SEntry::y);
    if (first != m_entries.begin())
        --first;

    std::unordered_set<std::string> laidOut;
    bool                            detailsLaidOut = false;

    for (auto it = first; it != m_entries.end() && it->y < BOTTOM; ++it) {
        const auto& ENTRY = *it;
        const auto& GROUP = m_groups[ENTRY.group];

        if (ENTRY.details) {
            m_detailsPanel->setPosition(ENTRY.y);

            if (!m_detailsLaidOut)
                m_content->addChild(m_detailsPanel->element());

            detailsLaidOut = true;
            continue;
        }

        const auto KEY = key(ENTRY);

        auto&      row = m_rows[KEY];
        if (!row) {
            row = makeUnique<CProcessRow>(
                m_backend.lock(), m_icons != nullptr,
                [this, KEY] {
                    select(KEY);
                    activateSelection();
                },
                [this, KEY] { openMenu(KEY); });
            row->setColumns(m_columns);
        }

        row->setSelected(KEY == m_selected);

        if (ENTRY.process) {
            const auto& PROCESS = GROUP.processes[*ENTRY.process];
            row->showProcess(PROCESS, m_users.name(PROCESS.uid), GROUP.processes.size() > 1, m_heatScale, m_uptime);
        } else
            row->showGroup(GROUP.summary, m_users.name(GROUP.summary.uid), GROUP.processes.size(), m_expanded.contains("g:" + GROUP.key), m_heatScale, m_uptime);

        // what's in a group is the group's
        if (m_icons)
            row->setIcon(ENTRY.process && GROUP.processes.size() > 1 ? nullptr : m_icons->icon(GROUP.summary.name));

        row->setPlace(ENTRY.y, ENTRY.striped);

        if (!m_laidOut.contains(KEY))
            m_content->addChild(row->element());

        laidOut.emplace(KEY);
    }

    // the ones that went out of view
    for (const auto& KEY : m_laidOut) {
        if (!laidOut.contains(KEY))
            m_content->removeChild(m_rows[KEY]->element());
    }

    if (m_detailsLaidOut && !detailsLaidOut)
        m_content->removeChild(m_detailsPanel->element());

    m_laidOut        = std::move(laidOut);
    m_detailsLaidOut = detailsLaidOut;
}
