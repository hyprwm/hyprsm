#include "CpuView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
#include "Stats.hpp"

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

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t GAP             = 8;
constexpr double CORE_HEIGHT     = 20;
constexpr double BAR_HEIGHT      = 8;

constexpr size_t CORE_COLUMNS     = 4;
constexpr double CORE_GAP         = 24;
constexpr double CORE_LABEL_WIDTH = 64;
constexpr double CORE_VALUE_WIDTH = 52;

constexpr size_t STAT_COLUMNS = 4;

// what's not known, e.g. a speed in a virtual machine
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown, the caches come last
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_UTILIZATION = 0,
    STAT_SPEED,
    STAT_MAX_SPEED,
    STAT_PROCESSES,
    STAT_THREADS,
    STAT_UPTIME,
    STAT_CORES,
    STAT_LOGICAL_PROCESSORS,
    STAT_TEMPERATURE,
    STAT_STALLED,
    STAT_FIRST_CACHE,
};

static std::vector<std::string> statLabels(const Proc::SCpuInfo& info) {
    std::vector<std::string> labels = {
        I18n::localize(I18n::TXT_KEY_STAT_UTILIZATION), I18n::localize(I18n::TXT_KEY_STAT_SPEED),
        I18n::localize(I18n::TXT_KEY_STAT_MAX_SPEED),   I18n::localize(I18n::TXT_KEY_STAT_PROCESSES),
        I18n::localize(I18n::TXT_KEY_STAT_THREADS),     I18n::localize(I18n::TXT_KEY_STAT_UPTIME),
        I18n::localize(I18n::TXT_KEY_STAT_CORES),       I18n::localize(I18n::TXT_KEY_STAT_LOGICAL_PROCESSORS),
        I18n::localize(I18n::TXT_KEY_STAT_TEMPERATURE), I18n::localize(I18n::TXT_KEY_STAT_STALLED),
    };

    for (size_t level = 1; level <= info.caches.size(); ++level) {
        labels.emplace_back(I18n::localize(I18n::TXT_KEY_STAT_CACHE, {{"level", std::to_string(level)}}));
    }

    return labels;
}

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
    m_graph    = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_coreGrid = CColumnLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    const auto NAME = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    NAME->setText(std::string{sampler.cpuInfo().name});

    const auto& INFO = sampler.cpuInfo();
    m_stats          = makeUnique<CStats>(backend, statLabels(INFO), STAT_COLUMNS);

    // what doesn't change
    m_stats->set(STAT_MAX_SPEED, INFO.maxSpeed > 0 ? Info::readableSpeed(INFO.maxSpeed) : std::string{UNKNOWN});
    m_stats->set(STAT_CORES, std::to_string(INFO.cores));
    m_stats->set(STAT_LOGICAL_PROCESSORS, std::to_string(INFO.threads));

    for (size_t i = 0; i < INFO.caches.size(); ++i) {
        m_stats->set(STAT_FIRST_CACHE + i, Info::readableSize(INFO.caches[i]));
    }

    m_layout->addChild(UI::detailsHeader(m_backend, title(), NAME));
    const auto MAXIMUM = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    MAXIMUM->setText(Info::readablePercent(1));

    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_UTILIZATION), MAXIMUM, sampler.cpuHistory().length()));
    m_layout->addChild(m_stats->element());
    m_layout->addChild(m_coreGrid);
}

CCpuView::~CCpuView() = default;

std::string CCpuView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_CPU);
}

std::string CCpuView::subtitle(const CSampler& sampler) const {
    const auto USAGE = Info::readablePercent(current(sampler.cpuHistory()));
    const auto SPEED = sampler.latest().cpuSpeed;

    return SPEED ? std::format("{} · {}", USAGE, Info::readableSpeed(*SPEED)) : USAGE;
}

const CHistory& CCpuView::history(const CSampler& sampler) const {
    return sampler.cpuHistory();
}

double CCpuView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CCpuView::element() const {
    return m_layout;
}

void CCpuView::update(const CSampler& sampler) {
    const auto& LATEST = sampler.latest();
    const auto& CORES  = LATEST.cores;

    m_graph->setHistory(sampler.cpuHistory());

    m_stats->set(STAT_UTILIZATION, Info::readablePercent(current(sampler.cpuHistory())));
    m_stats->set(STAT_SPEED, LATEST.cpuSpeed ? Info::readableSpeed(*LATEST.cpuSpeed) : std::string{UNKNOWN});
    m_stats->set(STAT_PROCESSES, std::to_string(LATEST.processes.size()));
    m_stats->set(STAT_THREADS, std::to_string(LATEST.threads));
    m_stats->set(STAT_UPTIME, LATEST.uptime ? Info::readableDuration(*LATEST.uptime) : std::string{UNKNOWN});
    m_stats->set(STAT_TEMPERATURE, LATEST.cpuTemperature ? Info::readableTemperature(*LATEST.cpuTemperature) : std::string{UNKNOWN});
    m_stats->set(STAT_STALLED, LATEST.cpuPressure ? Info::readablePercent(LATEST.cpuPressure->some) : std::string{UNKNOWN});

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
