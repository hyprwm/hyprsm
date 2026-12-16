#include "Stats.hpp"
#include "Details.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr size_t ROW_GAP = 12;

CStats::CStats(SP<IBackend> backend, std::vector<std::string> labels, size_t columns) {
    const auto WEAK = WP<IBackend>{backend};

    m_layout = CColumnLayoutBuilder::begin()->gap(ROW_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    SP<CRowLayoutElement> row;

    for (size_t i = 0; i < labels.size(); ++i) {
        if (i % columns == 0) {
            row = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
            m_layout->addChild(row);
        }

        // only the first growing one would grow, so they're split evenly instead
        const auto CELL = CColumnLayoutBuilder::begin()
                              ->align(HT_LAYOUT_ALIGN_START)
                              ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1.0 / sc<double>(columns), 1.0}})
                              ->commence();

        const auto LABEL = UI::detailsText(WEAK, true);
        LABEL->setText(std::move(labels[i]));

        m_values.emplace_back(UI::detailsText(WEAK, false, CFontSize::HT_FONT_H3));

        CELL->addChild(LABEL);
        CELL->addChild(m_values.back());
        row->addChild(CELL);
    }

    m_shown.resize(m_values.size());
}

SP<IElement> CStats::element() const {
    return m_layout;
}

void CStats::set(size_t index, std::string&& value) {
    if (index >= m_values.size() || m_shown[index] == value)
        return;

    m_shown[index] = std::move(value);
    m_values[index]->setText(m_shown[index]);
}
