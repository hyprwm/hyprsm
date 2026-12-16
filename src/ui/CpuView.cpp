#include "CpuView.hpp"
#include "Details.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/ProgressBar.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT = 200;
constexpr size_t GAP          = 8;
constexpr double CORE_HEIGHT  = 20;
constexpr double BAR_HEIGHT   = 8;

constexpr size_t CORE_COLUMNS     = 4;
constexpr double CORE_GAP         = 24;
constexpr double CORE_LABEL_WIDTH = 64;
constexpr double CORE_VALUE_WIDTH = 52;

// so it doesn't move the rest around when it changes
static SP<IElement> fixedWidth(SP<IElement> content, double width, bool alignRight) {
    const auto BOX = CRowLayoutBuilder::begin()
                         ->align(HT_LAYOUT_ALIGN_CENTER)
                         ->justify(alignRight ? HT_LAYOUT_JUSTIFY_END : HT_LAYOUT_JUSTIFY_START)
                         ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {width, 1.0}})
                         ->commence();

    BOX->addChild(content);
    return BOX;
}

// the first sample has nothing to compare to
static double current(const CHistory& history) {
    return history.values().empty() ? 0 : history.values().back();
}

CCpuView::CCpuView(SP<IBackend> backend, const CSampler& sampler) : m_backend(backend) {
    m_layout   = UI::detailsLayout();
    m_graph    = makeUnique<CGraph>(backend);
    m_coreGrid = CColumnLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    const auto NAME = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    NAME->setText(std::string{sampler.cpuInfo().name});

    m_layout->addChild(UI::detailsHeader(m_backend, title(), NAME));
    m_layout->addChild(UI::graphBox(m_graph, GRAPH_HEIGHT));
    m_layout->addChild(m_coreGrid);
}

CCpuView::~CCpuView() = default;

std::string CCpuView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_CPU);
}

bool CCpuView::available(const CSampler& sampler) const {
    return true;
}

std::string CCpuView::subtitle(const CSampler& sampler) const {
    const auto USAGE = Info::readablePercent(current(sampler.cpuHistory()));
    const auto SPEED = sampler.latest().cpuSpeed;

    return SPEED ? std::format("{} · {}", USAGE, Info::readableSpeed(*SPEED)) : USAGE;
}

const CHistory& CCpuView::history(const CSampler& sampler) const {
    return sampler.cpuHistory();
}

SP<IElement> CCpuView::element() const {
    return m_layout;
}

void CCpuView::update(const CSampler& sampler) {
    const auto& CORES = sampler.latest().cores;

    m_graph->setHistory(sampler.cpuHistory());

    if (CORES.size() != m_cores.size())
        buildCores(CORES.size());

    for (size_t i = 0; i < CORES.size(); ++i) {
        m_cores[i].bar->setValue(CORES[i]);
        m_cores[i].value->setText(Info::readablePercent(CORES[i]));
    }
}

void CCpuView::buildCores(size_t count) {
    m_coreGrid->clearChildren();
    m_cores.clear();

    SP<CRowLayoutElement> row;

    for (size_t i = 0; i < count; ++i) {
        const auto COLUMN = i % CORE_COLUMNS;

        if (COLUMN == 0) {
            row = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, CORE_HEIGHT}})->commence();
            m_coreGrid->addChild(row);
        }

        // only the first growing one would grow, so they're split evenly instead
        const auto CELL = CRowLayoutBuilder::begin()
                              ->gap(GAP)
                              ->align(HT_LAYOUT_ALIGN_CENTER)
                              ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1.0 / CORE_COLUMNS, 1.0}})
                              ->commence();

        // apart from the one before it
        if (COLUMN != 0)
            CELL->addChild(CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {CORE_GAP - GAP, 1.0}})->commence());

        const auto LABEL = UI::detailsText(m_backend);
        LABEL->setText(I18n::localize(I18n::TXT_KEY_UTILIZATION_CORE, {{"index", std::to_string(i)}}));

        SCore core = {
            .bar   = CProgressBarBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {0.0, BAR_HEIGHT}})->commence(),
            .value = UI::detailsText(m_backend),
        };
        core.bar->setGrow(true, false);

        CELL->addChild(fixedWidth(LABEL, CORE_LABEL_WIDTH, false));
        CELL->addChild(core.bar);
        CELL->addChild(fixedWidth(core.value, CORE_VALUE_WIDTH, true));
        row->addChild(CELL);

        m_cores.emplace_back(std::move(core));
    }
}
