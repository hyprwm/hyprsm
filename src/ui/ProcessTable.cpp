#include "ProcessTable.hpp"
#include "ProcessColumns.hpp"
#include "ProcessRow.hpp"

#include "../i18n/Engine.hpp"
#include "../proc/Signal.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>
#include <hyprtoolkit/window/ContextMenu.hpp>
#include <hyprtoolkit/window/Window.hpp>

using namespace Hyprtoolkit;

constexpr double HEADER_HEIGHT = 24;
constexpr size_t GAP           = 12;
constexpr float  PADDING       = 4;

constexpr auto   HEADERS = std::to_array<I18n::eTextKeys>({
    I18n::TXT_KEY_COLUMN_NAME,
    I18n::TXT_KEY_COLUMN_PID,
    I18n::TXT_KEY_COLUMN_USER,
    I18n::TXT_KEY_COLUMN_CPU,
    I18n::TXT_KEY_COLUMN_MEMORY,
});

static_assert(HEADERS.size() == UI::PROCESS_COLUMN_COUNT);

// the name is the process'
static SP<CContextMenuItem> menuItem(I18n::eTextKeys key, const std::string& name, std::function<void()>&& action) {
    return CContextMenuItemBuilder::begin()->name(I18n::localize(key, {{"name", name}}))->onActivated([action = std::move(action)](SP<CContextMenuItem>) { action(); })->commence();
}

CProcessTable::CProcessTable(SP<IBackend> backend, WP<IWindow> window) : m_backend(backend), m_window(window) {
    const auto LAYOUT = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_layout          = LAYOUT;

    m_scroll = CScrollAreaBuilder::begin()
                   ->scrollY(true)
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
                setProcesses(*std::exchange(m_pending, std::nullopt));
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
    const auto ROW  = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, HEADER_HEIGHT}})->commence();
    ROW->setMargin(PADDING);

    for (size_t i = 0; i < HEADERS.size(); ++i) {
        const auto COLUMN = sc<UI::eProcessColumn>(i);

        m_headers[i] = CTextBuilder::begin()
                           ->markup(false)
                           ->color([WEAK] { return WEAK->getPalette()->m_colors.text.darken(0.3F); })
                           ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                           ->noEllipsize(true)
                           ->commence();

        const auto CELL = UI::processCell(COLUMN, m_headers[i]);
        CELL->setReceivesMouse(true);
        CELL->setPointerShape(HT_POINTER_POINTER);
        CELL->setMouseButton([this, COLUMN](Input::eMouseButton button, bool down) {
            if (button == Input::MOUSE_BUTTON_LEFT && down)
                sortBy(COLUMN);
        });

        ROW->addChild(CELL);
    }

    updateHeader();
    return ROW;
}

void CProcessTable::sortBy(UI::eProcessColumn column) {
    m_sort = UI::nextSort(m_sort, column);

    updateHeader();
    show();
}

void CProcessTable::updateHeader() {
    for (size_t i = 0; i < HEADERS.size(); ++i) {
        const auto ARROW = i == m_sort.column ? (m_sort.descending ? " ↓" : " ↑") : "";
        m_headers[i]->setText(I18n::localize(HEADERS[i]) + ARROW);
    }
}

void CProcessTable::openMenu(int32_t pid, const std::string& name) {
    m_menu->rebuild()
        ->items({
            menuItem(I18n::TXT_KEY_MENU_END, name, [pid] { Proc::terminate(pid); }),
            menuItem(I18n::TXT_KEY_MENU_KILL, name, [pid] { Proc::kill(pid); }),
        })
        ->commence();

    const auto WINDOW = m_window.lock();
    m_menu->open(WINDOW, WINDOW->cursorPos());
}

void CProcessTable::setProcesses(std::vector<Proc::SProcessUsage>&& processes) {
    // what the menu is for would move away from under it
    if (m_menu->isOpen()) {
        m_pending = std::move(processes);
        return;
    }

    m_processes = std::move(processes);

    // the rows of the gone ones go with them
    std::unordered_set<int32_t> pids;
    for (const auto& process : m_processes) {
        pids.emplace(process.pid);
    }

    std::erase_if(m_rows, [this, &pids](const auto& pair) {
        if (pids.contains(pair.first))
            return false;

        if (m_laidOut.erase(pair.first))
            m_content->removeChild(pair.second->element());

        return true;
    });

    show();
}

void CProcessTable::show() {
    UI::sortProcesses(m_processes, m_sort, m_users);

    m_content->rebuild()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, sc<double>(m_processes.size()) * UI::PROCESS_ROW_HEIGHT}})->commence();

    layoutRows();
}

void CProcessTable::layoutRows() {
    const auto                  SCROLL = m_scroll->getCurrentScroll().y;
    const auto                  FIRST  = std::min(m_processes.size(), sc<size_t>(std::max(0.0, std::floor(SCROLL / UI::PROCESS_ROW_HEIGHT))));
    const auto                  LAST   = std::min(m_processes.size(), sc<size_t>(std::ceil((SCROLL + m_scroll->size().y) / UI::PROCESS_ROW_HEIGHT)) + 1);

    std::unordered_set<int32_t> laidOut;

    for (size_t i = FIRST; i < LAST; ++i) {
        const auto& PROCESS = m_processes[i];

        auto&       row = m_rows[PROCESS.pid];
        if (!row)
            row = makeUnique<CProcessRow>(m_backend.lock(), [this](int32_t pid, const std::string& name) { openMenu(pid, name); });

        row->update(PROCESS, m_users.name(PROCESS.uid));
        row->setIndex(i);

        if (!m_laidOut.contains(PROCESS.pid))
            m_content->addChild(row->element());

        laidOut.emplace(PROCESS.pid);
    }

    // the ones that went out of view
    for (const auto PID : m_laidOut) {
        if (!laidOut.contains(PID))
            m_content->removeChild(m_rows[PID]->element());
    }

    m_laidOut = std::move(laidOut);
}
