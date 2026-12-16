#include "UtilizationPage.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/ProgressBar.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr size_t SECTION_GAP  = 24;
constexpr size_t GAP          = 8;
constexpr double GRAPH_HEIGHT = 140;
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

// a graph is as big as what it's in
static SP<IElement> graphBox(const UP<CGraph>& graph) {
    const auto BOX = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, GRAPH_HEIGHT}})->commence();

    BOX->addChild(graph->element());
    return BOX;
}

static SP<CColumnLayoutElement> group() {
    return CColumnLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
}

CUtilizationPage::CUtilizationPage(SP<IBackend> backend, WP<CSampler> sampler) : m_backend(backend), m_sampler(sampler) {
    m_scroll = CScrollAreaBuilder::begin()->scrollY(true)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();

    m_cpuValue = text();
    m_cpuGraph = makeUnique<CGraph>(backend);
    m_coreGrid = group();

    const auto CPU = group();
    CPU->addChild(section(I18n::localize(I18n::TXT_KEY_UTILIZATION_CPU), m_cpuValue));
    CPU->addChild(graphBox(m_cpuGraph));
    CPU->addChild(m_coreGrid);

    m_memoryValue = text();
    m_memoryGraph = makeUnique<CGraph>(backend);

    const auto MEMORY = group();
    MEMORY->addChild(section(I18n::localize(I18n::TXT_KEY_UTILIZATION_MEMORY), m_memoryValue));
    MEMORY->addChild(graphBox(m_memoryGraph));

    m_swapValue = text();
    m_swapBar   = CProgressBarBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, BAR_HEIGHT}})->commence();

    const auto SWAP = group();
    SWAP->addChild(section(I18n::localize(I18n::TXT_KEY_UTILIZATION_SWAP), m_swapValue));
    SWAP->addChild(m_swapBar);
    m_swapSection = SWAP;

    const auto CONTENT = CColumnLayoutBuilder::begin()->gap(SECTION_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    CONTENT->addChild(CPU);
    CONTENT->addChild(MEMORY);
    CONTENT->addChild(SWAP);
    m_scroll->addChild(CONTENT);

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CUtilizationPage::~CUtilizationPage() = default;

SP<IElement> CUtilizationPage::element() const {
    return m_scroll;
}

SP<CTextElement> CUtilizationPage::text() const {
    const auto WEAK = m_backend;

    return CTextBuilder::begin()
        ->markup(false)
        ->color([WEAK] { return WEAK->getPalette()->m_colors.text; })
        ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
        ->noEllipsize(true)
        ->commence();
}

SP<IElement> CUtilizationPage::section(std::string&& title, SP<CTextElement> value) const {
    const auto ROW = CRowLayoutBuilder::begin()
                         ->align(HT_LAYOUT_ALIGN_CENTER)
                         ->justify(HT_LAYOUT_JUSTIFY_SPACE_BETWEEN)
                         ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                         ->commence();

    const auto TITLE = text();
    TITLE->rebuild()->text(std::move(title))->fontSize({CFontSize::HT_FONT_H3})->commence();

    ROW->addChild(TITLE);
    ROW->addChild(value);
    return ROW;
}

void CUtilizationPage::buildCores(size_t count) {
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

        const auto LABEL = text();
        LABEL->setText(I18n::localize(I18n::TXT_KEY_UTILIZATION_CORE, {{"index", std::to_string(i)}}));

        SCore core = {
            .bar   = CProgressBarBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {0.0, BAR_HEIGHT}})->commence(),
            .value = text(),
        };
        core.bar->setGrow(true, false);

        CELL->addChild(fixedWidth(LABEL, CORE_LABEL_WIDTH, false));
        CELL->addChild(core.bar);
        CELL->addChild(fixedWidth(core.value, CORE_VALUE_WIDTH, true));
        row->addChild(CELL);

        m_cores.emplace_back(std::move(core));
    }
}

void CUtilizationPage::update() {
    updateCpu();
    updateMemory();
}

void CUtilizationPage::updateCpu() {
    const auto& HISTORY = m_sampler->cpuHistory().values();
    const auto& CORES   = m_sampler->latest().cores;

    // the first sample has nothing to compare to
    m_cpuValue->setText(Info::readablePercent(HISTORY.empty() ? 0 : HISTORY.back()));
    m_cpuGraph->setHistory(m_sampler->cpuHistory());

    if (CORES.size() != m_cores.size())
        buildCores(CORES.size());

    for (size_t i = 0; i < CORES.size(); ++i) {
        m_cores[i].bar->setValue(CORES[i]);
        m_cores[i].value->setText(Info::readablePercent(CORES[i]));
    }
}

void CUtilizationPage::updateMemory() {
    const auto& MEMORY = m_sampler->latest().memory;
    if (!MEMORY)
        return;

    m_memoryValue->setText(I18n::localize(I18n::TXT_KEY_UTILIZATION_USED,
                                          {
                                              {"used", Info::readableSize(MEMORY->total - MEMORY->available)},
                                              {"total", Info::readableSize(MEMORY->total)},
                                          }));
    m_memoryGraph->setHistory(m_sampler->memoryHistory());

    m_swapSection->setVisible(MEMORY->swapTotal > 0);
    if (MEMORY->swapTotal == 0)
        return;

    m_swapValue->setText(I18n::localize(I18n::TXT_KEY_UTILIZATION_USED,
                                        {
                                            {"used", Info::readableSize(MEMORY->swapTotal - MEMORY->swapFree)},
                                            {"total", Info::readableSize(MEMORY->swapTotal)},
                                        }));
    m_swapBar->setValue(m_sampler->swapHistory().values().back());
}
