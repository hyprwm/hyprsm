#include "CompositionBar.hpp"
#include "Details.hpp"

#include <algorithm>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr double    BAR_HEIGHT    = 28;
constexpr size_t    GAP           = 8;
constexpr size_t    LEGEND_GAP    = 16;
constexpr double    SWATCH_SIZE   = 10;
constexpr double    LEGEND_HEIGHT = 20;

static CDynamicSize segmentSize(double fraction) {
    return {CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {std::clamp(fraction, 0.0, 1.0), 1.0}};
}

CCompositionBar::CCompositionBar(SP<IBackend> backend, std::vector<SPart> parts) {
    const auto WEAK = WP<IBackend>{backend};

    m_layout = CColumnLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    const auto BAR = CRectangleBuilder::begin()
                         ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                         ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                         ->borderThickness(1)
                         ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, BAR_HEIGHT}})
                         ->commence();

    const auto SEGMENTS = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    const auto LEGEND   = CRowLayoutBuilder::begin()->gap(LEGEND_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, LEGEND_HEIGHT}})->commence();

    for (auto& part : parts) {
        auto color = part.color;

        m_segments.emplace_back(CRectangleBuilder::begin()->color(std::move(color))->size(segmentSize(0))->commence());
        SEGMENTS->addChild(m_segments.back());

        const auto ITEM =
            CRowLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_CENTER)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
        const auto SWATCH = CRectangleBuilder::begin()
                                ->color(std::move(part.color))
                                ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SWATCH_SIZE, SWATCH_SIZE}})
                                ->commence();
        const auto NAME = UI::detailsText(WEAK, true);
        NAME->setText(std::move(part.name));

        ITEM->addChild(SWATCH);
        ITEM->addChild(NAME);
        LEGEND->addChild(ITEM);
    }

    m_fractions.resize(m_segments.size());

    BAR->addChild(SEGMENTS);
    m_layout->addChild(BAR);
    m_layout->addChild(LEGEND);
}

SP<IElement> CCompositionBar::element() const {
    return m_layout;
}

void CCompositionBar::set(const std::vector<double>& fractions) {
    for (size_t i = 0; i < m_segments.size() && i < fractions.size(); ++i) {
        // every change is another layout
        if (fractions[i] == m_fractions[i])
            continue;

        m_fractions[i] = fractions[i];
        m_segments[i]->rebuild()->size(segmentSize(fractions[i]))->commence();
    }
}
