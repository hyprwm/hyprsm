#include "ProcessColumns.hpp"

#include <array>

#include <hyprtoolkit/element/RowLayout.hpp>

using namespace Hyprtoolkit;

// the name grows instead
constexpr std::array<double, UI::PROCESS_COLUMN_COUNT> WIDTHS = {0, 80, 120, 80, 100};

SP<IElement>                                           UI::processCell(eProcessColumn column, SP<IElement> content) {
    // numbers are easier to compare on the right
    const auto ALIGN_RIGHT = column == PROCESS_COLUMN_PID || column == PROCESS_COLUMN_CPU || column == PROCESS_COLUMN_MEMORY;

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
