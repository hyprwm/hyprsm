#include "Tabs.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Button.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr double BAR_HEIGHT   = 30;
constexpr double BUTTON_WIDTH = 128;
constexpr size_t GAP          = 8;
constexpr float  PADDING      = 8;
constexpr int    BORDER       = 1;

CTabs::CTabs(SP<IBackend> backend) {
    const auto WEAK = WP<IBackend>{backend};

    m_layout = CColumnLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_bar    = CRowLayoutBuilder::begin()
                ->gap(GAP)
                ->justify(HT_LAYOUT_JUSTIFY_CENTER)
                ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, BAR_HEIGHT}})
                ->commence();

    // whatever the bar doesn't take, apart from the background
    const auto PANEL = CRectangleBuilder::begin()
                           ->color([WEAK] { return WEAK->getPalette()->m_colors.base; })
                           ->rounding(backend->getPalette()->m_vars.bigRounding)
                           ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                           ->borderThickness(BORDER)
                           ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1, 0}})
                           ->commence();
    PANEL->setGrow(true);

    m_area = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_area->setMargin(PADDING);

    PANEL->addChild(m_area);
    m_layout->addChild(m_bar);
    m_layout->addChild(PANEL);
}

SP<IElement> CTabs::element() const {
    return m_layout;
}

void CTabs::add(std::string&& name, SP<IElement> page) {
    const auto INDEX  = m_tabs.size();
    const auto BUTTON = CButtonBuilder::begin()
                            ->label(std::move(name))
                            ->markup(false)
                            ->noBorder(true)
                            ->onMainClick([this, INDEX](SP<CButtonElement>) { show(INDEX); })
                            // all as wide, so they look like they belong together
                            ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {BUTTON_WIDTH, 1.0}})
                            ->commence();

    m_bar->addChild(BUTTON);
    m_tabs.emplace_back(STab{.button = BUTTON, .page = std::move(page)});

    if (!m_shown)
        show(INDEX);
}

void CTabs::show(size_t index) {
    if (index >= m_tabs.size() || index == m_shown)
        return;

    if (m_shown)
        m_tabs[*m_shown].button->rebuild()->accent(false)->commence();

    m_shown = index;
    m_tabs[index].button->rebuild()->accent(true)->commence();

    m_area->clearChildren();
    m_area->addChild(m_tabs[index].page);
}

std::optional<size_t> CTabs::shown() const {
    return m_shown;
}
