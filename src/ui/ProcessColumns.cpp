#include "ProcessColumns.hpp"

#include <array>

#include <hyprtoolkit/element/RowLayout.hpp>

using namespace Hyprtoolkit;

// the name grows instead
constexpr std::array<double, UI::PROCESS_COLUMN_COUNT> WIDTHS = {0, 72, 110, 64, 90, 90, 64};

SP<IElement>                                           UI::processCell(eProcessColumn column, SP<IElement> content) {
    // numbers are easier to compare on the right
    const auto ALIGN_RIGHT = column != PROCESS_COLUMN_NAME && column != PROCESS_COLUMN_USER;

    const auto CELL = CRowLayoutBuilder::begin()
                          ->align(HT_LAYOUT_ALIGN_CENTER)
                          ->justify(ALIGN_RIGHT ? HT_LAYOUT_JUSTIFY_END : HT_LAYOUT_JUSTIFY_START)
                          ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {WIDTHS[column], 1.0}})
                          ->commence();

    if (column == PROCESS_COLUMN_NAME)
        CELL->setGrow(true);

    CELL->addChild(content);
    return CELL;
}

UI::SProcessColumnSpan UI::processColumnSpan(eProcessColumn column) {
    constexpr auto HALF_GAP = PROCESS_COLUMN_GAP / 2.0;

    double         right = PROCESS_ROW_PADDING - HALF_GAP;
    for (size_t after = column + 1; after < PROCESS_COLUMN_COUNT; ++after) {
        right += WIDTHS[after] + PROCESS_COLUMN_GAP;
    }

    SProcessColumnSpan span = {.right = right, .width = WIDTHS[column] + PROCESS_COLUMN_GAP};

    // the last one ends with the row
    if (span.right < 0) {
        span.width += span.right;
        span.right = 0;
    }

    return span;
}
