#include "UtilizationPage.hpp"
#include "CpuView.hpp"
#include "DeviceButton.hpp"
#include "MemoryView.hpp"
#include "SwapView.hpp"

#include "../sampler/Sampler.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>

using namespace Hyprtoolkit;

constexpr size_t GAP           = 16;
constexpr size_t SIDEBAR_GAP   = 4;
constexpr double SIDEBAR_WIDTH = 260;
constexpr float  PADDING       = 4;

// of hyprtoolkit's scrollbar, with a bit of space
constexpr double SCROLLBAR_ROOM = 12;

CUtilizationPage::CUtilizationPage(SP<IBackend> backend, WP<CSampler> sampler) : m_sampler(sampler) {
    m_layout = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_layout->setMargin(PADDING);

    m_sidebar = CColumnLayoutBuilder::begin()->gap(SIDEBAR_GAP)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {SIDEBAR_WIDTH, 1.0}})->commence();

    // whatever the sidebar leaves, there can be a lot of cores
    const auto SCROLL =
        CScrollAreaBuilder::begin()->scrollY(true)->showScrollbar(true)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {0.0, 1.0}})->commence();
    SCROLL->setGrow(true);

    m_details = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_AUTO, {0.0, 1.0}})->commence();
    m_details->setGrow(true);

    // the scrollbar goes over the end of what's laid out by itself, there's room for it instead
    const auto CONTENT = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    CONTENT->addChild(m_details);
    CONTENT->addChild(CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SCROLLBAR_ROOM, 1.0}})->commence());

    SCROLL->addChild(CONTENT);
    m_layout->addChild(m_sidebar);
    m_layout->addChild(SCROLL);

    add(backend, makeUnique<CCpuView>(backend, *sampler));
    add(backend, makeUnique<CMemoryView>(backend, *sampler));
    add(backend, makeUnique<CSwapView>(backend, *sampler));
    select(0);

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CUtilizationPage::~CUtilizationPage() = default;

SP<IElement> CUtilizationPage::element() const {
    return m_layout;
}

void CUtilizationPage::add(SP<IBackend> backend, UP<IUtilizationView>&& view) {
    const auto INDEX  = m_parts.size();
    auto       button = makeUnique<CDeviceButton>(backend, view->title(), [this, INDEX] { select(INDEX); });

    m_sidebar->addChild(button->element());
    m_parts.emplace_back(SPart{.view = std::move(view), .button = std::move(button)});
}

void CUtilizationPage::select(size_t index) {
    m_selected = index;

    for (size_t i = 0; i < m_parts.size(); ++i) {
        m_parts[i].button->setSelected(i == index);
    }

    m_details->clearChildren();
    m_details->addChild(m_parts[index].view->element());
    m_parts[index].view->update(*m_sampler);
}

void CUtilizationPage::update() {
    const auto& SAMPLER = *m_sampler;

    for (size_t i = 0; i < m_parts.size(); ++i) {
        auto&      part      = m_parts[i];
        const auto AVAILABLE = part.view->available(SAMPLER);

        if (part.button->element()->visible() != AVAILABLE)
            part.button->element()->setVisible(AVAILABLE);

        part.button->setSubtitle(part.view->subtitle(SAMPLER));
        part.button->setHistory(part.view->history(SAMPLER));

        // the others aren't shown
        if (i == m_selected)
            part.view->update(SAMPLER);
    }
}
