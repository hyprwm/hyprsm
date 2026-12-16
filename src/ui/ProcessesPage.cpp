#include "ProcessesPage.hpp"
#include "ProcessColumns.hpp"
#include "ProcessRow.hpp"

#include "../i18n/Engine.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>
#include <array>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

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

CProcessesPage::CProcessesPage(SP<IBackend> backend, WP<CSampler> sampler) : m_backend(backend), m_sampler(sampler) {
    m_layout = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();

    const auto SCROLL = CScrollAreaBuilder::begin()->scrollY(true)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})->commence();
    SCROLL->setGrow(true);

    m_list = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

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

SP<IElement> CProcessesPage::header() const {
    const auto WEAK = m_backend;
    const auto ROW  = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, HEADER_HEIGHT}})->commence();
    ROW->setMargin(PADDING);

    for (size_t column = 0; column < HEADERS.size(); ++column) {
        const auto TEXT = CTextBuilder::begin()
                              ->text(I18n::localize(HEADERS[column]))
                              ->markup(false)
                              ->color([WEAK] { return WEAK->getPalette()->m_colors.text.darken(0.3F); })
                              ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                              ->noEllipsize(true)
                              ->commence();

        ROW->addChild(UI::processCell(sc<UI::eProcessColumn>(column), TEXT));
    }

    return ROW;
}

void CProcessesPage::update() {
    auto processes = m_sampler->latest().processes;

    // ties by pid, so they don't jump around
    std::ranges::sort(processes, [](const auto& a, const auto& b) { return a.cpu != b.cpu ? a.cpu > b.cpu : a.pid < b.pid; });

    std::unordered_map<int32_t, UP<CProcessRow>> rows;
    std::vector<int32_t>                         order;
    rows.reserve(processes.size());
    order.reserve(processes.size());

    for (const auto& process : processes) {
        auto node = m_rows.extract(process.pid);
        auto row  = node ? std::move(node.mapped()) : makeUnique<CProcessRow>(m_backend.lock());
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
