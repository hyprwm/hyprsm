#include "ProcessColumns.hpp"

#include "../i18n/Engine.hpp"

#include <array>

#include <hyprtoolkit/element/RowLayout.hpp>

using namespace Hyprtoolkit;

// the name grows instead
constexpr std::array<double, UI::PROCESS_COLUMN_COUNT> WIDTHS = {0, 72, 110, 48, 64, 90, 64, 90, 90, 90, 64};

constexpr auto                                         TITLES = std::to_array<I18n::eTextKeys>({
    I18n::TXT_KEY_COLUMN_NAME,
    I18n::TXT_KEY_COLUMN_PID,
    I18n::TXT_KEY_COLUMN_USER,
    I18n::TXT_KEY_COLUMN_NICE,
    I18n::TXT_KEY_COLUMN_THREADS,
    I18n::TXT_KEY_COLUMN_RUNNING_FOR,
    I18n::TXT_KEY_COLUMN_CPU,
    I18n::TXT_KEY_COLUMN_MEMORY,
    I18n::TXT_KEY_COLUMN_SWAP,
    I18n::TXT_KEY_COLUMN_DISK,
    I18n::TXT_KEY_COLUMN_GPU,
});

static_assert(TITLES.size() == UI::PROCESS_COLUMN_COUNT);

std::string UI::processColumnTitle(eProcessColumn column) {
    return I18n::localize(TITLES[column]);
}

UI::CProcessColumns UI::defaultProcessColumns() {
    CProcessColumns columns;

    for (const auto COLUMN : {PROCESS_COLUMN_NAME, PROCESS_COLUMN_PID, PROCESS_COLUMN_USER, PROCESS_COLUMN_CPU, PROCESS_COLUMN_MEMORY, PROCESS_COLUMN_DISK, PROCESS_COLUMN_GPU}) {
        columns.set(COLUMN);
    }

    return columns;
}

SP<IElement> UI::processCell(eProcessColumn column, SP<IElement> content) {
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

UI::SProcessColumnSpan UI::processColumnSpan(eProcessColumn column, const CProcessColumns& shown) {
    constexpr auto HALF_GAP = PROCESS_COLUMN_GAP / 2.0;

    double         right = PROCESS_ROW_PADDING - HALF_GAP;
    for (size_t after = column + 1; after < PROCESS_COLUMN_COUNT; ++after) {
        if (shown.test(after))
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
