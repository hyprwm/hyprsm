#include "Details.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr size_t GAP        = 16;
constexpr size_t MARKER_GAP = 4;

SP<CTextElement> UI::detailsText(const WP<IBackend>& backend, bool dim, CFontSize::eSizingBase size) {
    return CTextBuilder::begin()
        ->markup(false)
        ->async(false)
        ->fontSize({size})
        ->color([backend, dim] {
            const auto TEXT = backend->getPalette()->m_colors.text;
            return dim ? TEXT.darken(0.3F) : TEXT;
        })
        ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
        ->noEllipsize(true)
        ->commence();
}

SP<IElement> UI::detailsHeader(const WP<IBackend>& backend, std::string&& title, SP<IElement> other) {
    const auto ROW = CRowLayoutBuilder::begin()
                         ->align(HT_LAYOUT_ALIGN_CENTER)
                         ->justify(HT_LAYOUT_JUSTIFY_SPACE_BETWEEN)
                         ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                         ->commence();

    const auto TITLE = detailsText(backend, false, CFontSize::HT_FONT_H1);
    TITLE->setText(std::move(title));

    ROW->addChild(TITLE);
    ROW->addChild(other);
    return ROW;
}

// two things on either side
static SP<IElement> sides(SP<IElement> left, SP<IElement> right) {
    const auto ROW = CRowLayoutBuilder::begin()
                         ->align(HT_LAYOUT_ALIGN_CENTER)
                         ->justify(HT_LAYOUT_JUSTIFY_SPACE_BETWEEN)
                         ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                         ->commence();

    ROW->addChild(left);
    ROW->addChild(right);
    return ROW;
}

SP<IElement> UI::markedGraph(const WP<IBackend>& backend, const UP<CGraph>& graph, double height, std::string&& title, SP<IElement> maximum, size_t seconds) {
    const auto LAYOUT = CColumnLayoutBuilder::begin()->gap(MARKER_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    // a graph is as big as what it's in
    const auto BOX = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, height}})->commence();
    BOX->addChild(graph->element());

    const auto TITLE = detailsText(backend, true, CFontSize::HT_FONT_SMALL);
    TITLE->setText(std::move(title));

    const auto SPAN = detailsText(backend, true, CFontSize::HT_FONT_SMALL);
    SPAN->setText(I18n::localize(I18n::TXT_KEY_GRAPH_SECONDS, {{"seconds", std::to_string(seconds)}}));

    const auto NOW = detailsText(backend, true, CFontSize::HT_FONT_SMALL);
    NOW->setText("0");

    LAYOUT->addChild(sides(TITLE, maximum));
    LAYOUT->addChild(BOX);
    LAYOUT->addChild(sides(SPAN, NOW));
    return LAYOUT;
}

SP<CColumnLayoutElement> UI::detailsLayout() {
    return CColumnLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
}
