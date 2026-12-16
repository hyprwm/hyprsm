#include "ProcessesPage.hpp"
#include "ProcessColumns.hpp"
#include "ProcessRow.hpp"

#include "../i18n/Engine.hpp"
#include "../proc/Signal.hpp"
#include "../sampler/Sampler.hpp"

#include <array>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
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

CProcessesPage::CProcessesPage(SP<IBackend> backend, WP<IWindow> window, WP<CSampler> sampler) : m_backend(backend), m_window(window), m_sampler(sampler) {
    m_layout = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();

    const auto SCROLL = CScrollAreaBuilder::begin()->scrollY(true)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})->commence();
    SCROLL->setGrow(true);

    m_list = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    m_menu = CContextMenuBuilder::begin()->commence();

    SCROLL->addChild(m_list);
    m_layout->addChild(header());
    m_layout->addChild(SCROLL);

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CProcessesPage::~CProcessesPage() = default;

SP<IElement> CProcessesPage::element() const {
    return m_layout;
}

SP<IElement> CProcessesPage::header() {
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

void CProcessesPage::openMenu(int32_t pid, const std::string& name) {
    m_menu->rebuild()
        ->items({
            menuItem(I18n::TXT_KEY_MENU_END, name, [pid] { Proc::terminate(pid); }),
            menuItem(I18n::TXT_KEY_MENU_KILL, name, [pid] { Proc::kill(pid); }),
        })
        ->commence();

    const auto WINDOW = m_window.lock();
    m_menu->open(WINDOW, WINDOW->cursorPos());
}

void CProcessesPage::sortBy(UI::eProcessColumn column) {
    m_sort = UI::nextSort(m_sort, column);

    updateHeader();
    update();
}

void CProcessesPage::updateHeader() {
    for (size_t i = 0; i < HEADERS.size(); ++i) {
        const auto ARROW = i == m_sort.column ? (m_sort.descending ? " ↓" : " ↑") : "";
        m_headers[i]->setText(I18n::localize(HEADERS[i]) + ARROW);
    }
}

void CProcessesPage::update() {
    auto processes = m_sampler->latest().processes;
    UI::sortProcesses(processes, m_sort, m_users);

    std::unordered_map<int32_t, UP<CProcessRow>> rows;
    std::vector<int32_t>                         order;
    rows.reserve(processes.size());
    order.reserve(processes.size());

    for (const auto& process : processes) {
        auto node = m_rows.extract(process.pid);
        auto row  = node ? std::move(node.mapped()) : makeUnique<CProcessRow>(m_backend.lock(), [this](int32_t pid, const std::string& name) { openMenu(pid, name); });
        row->update(process, m_users.name(process.uid));

        order.emplace_back(process.pid);
        rows.emplace(process.pid, std::move(row));
    }

    // the gone ones are dropped with the old rows
    m_rows = std::move(rows);

    if (order == m_order)
        return;

    m_order = std::move(order);
    m_list->clearChildren();

    for (const auto PID : m_order) {
        m_list->addChild(m_rows[PID]->element());
    }
}
