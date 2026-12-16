#include "GpuView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
#include "Stats.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>
#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 140;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;

// what's not known, e.g. a fan of a gpu without one
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_UTILIZATION = 0,
    STAT_DEDICATED,
    STAT_SHARED,
    STAT_CLOCK,
    STAT_MEMORY_CLOCK,
    STAT_TEMPERATURE,
    STAT_POWER,
    STAT_FAN,
};

// e.g. "3.4 GiB / 16.0 GiB"
static std::string usedOf(uint64_t used, uint64_t total) {
    return std::format("{} / {}", Info::readableSize(used), Info::readableSize(total));
}

static std::string megahertz(std::optional<uint64_t> clock) {
    return clock ? Info::readableSpeed(*clock * 1000) : std::string{UNKNOWN};
}

CGpuView::CGpuView(SP<IBackend> backend, const CSampler& sampler, std::string name) : m_backend(backend), m_name(std::move(name)) {
    m_layout      = UI::detailsLayout();
    m_vendor      = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_busyGraph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_vramGraph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_vramMaximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);

    const auto BUSY_MAXIMUM = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    BUSY_MAXIMUM->setText(Info::readablePercent(1));

    m_stats = makeUnique<CStats>(backend,
                                 std::vector<std::string>{
                                     I18n::localize(I18n::TXT_KEY_STAT_UTILIZATION),
                                     I18n::localize(I18n::TXT_KEY_STAT_DEDICATED),
                                     I18n::localize(I18n::TXT_KEY_STAT_SHARED_GPU),
                                     I18n::localize(I18n::TXT_KEY_STAT_CLOCK),
                                     I18n::localize(I18n::TXT_KEY_STAT_MEMORY_CLOCK),
                                     I18n::localize(I18n::TXT_KEY_STAT_TEMPERATURE),
                                     I18n::localize(I18n::TXT_KEY_STAT_POWER),
                                     I18n::localize(I18n::TXT_KEY_STAT_FAN),
                                 },
                                 STAT_COLUMNS);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_vendor));
    m_layout->addChild(UI::markedGraph(m_backend, m_busyGraph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_UTILIZATION), BUSY_MAXIMUM, sampler.historySeconds()));
    m_layout->addChild(UI::markedGraph(m_backend, m_vramGraph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_DEDICATED), m_vramMaximum, sampler.historySeconds()));
    m_layout->addChild(m_stats->element());

    update(sampler);
}

CGpuView::~CGpuView() = default;

std::optional<std::reference_wrapper<const SGpuSample>> CGpuView::gpu(const CSampler& sampler) const {
    const auto& GPUS = sampler.gpus();
    const auto  IT   = std::ranges::find(GPUS, m_name, [](const auto& sample) { return sample.gpu.name; });

    return IT == GPUS.end() ? std::nullopt : std::optional{std::cref(*IT)};
}

std::string CGpuView::title() const {
    return I18n::localize(I18n::TXT_KEY_GPU_TITLE, {{"name", m_name}});
}

std::string CGpuView::subtitle(const CSampler& sampler) const {
    const auto FOUND = gpu(sampler);
    if (!FOUND)
        return "";

    const auto& SAMPLE = FOUND->get();
    const auto  BUSY   = Info::readablePercent(SAMPLE.gpu.busy);

    return SAMPLE.temperature ? std::format("{} · {}", BUSY, Info::readableTemperature(*SAMPLE.temperature)) : BUSY;
}

const CHistory& CGpuView::history(const CSampler& sampler) const {
    const auto FOUND = gpu(sampler);
    return FOUND ? FOUND->get().busyHistory : m_noHistory;
}

double CGpuView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CGpuView::element() const {
    return m_layout;
}

void CGpuView::update(const CSampler& sampler) {
    const auto FOUND = gpu(sampler);
    if (!FOUND)
        return;

    const auto& SAMPLE = FOUND->get();
    const auto& GPU    = SAMPLE.gpu;

    m_vendor->setText(std::string{GPU.vendor});
    m_busyGraph->setHistory(SAMPLE.busyHistory);
    m_vramGraph->setHistory(SAMPLE.vramHistory);
    m_vramMaximum->setText(Info::readableSize(GPU.vramTotal));

    m_stats->set(STAT_UTILIZATION, Info::readablePercent(GPU.busy));
    m_stats->set(STAT_DEDICATED, usedOf(GPU.vramUsed, GPU.vramTotal));
    m_stats->set(STAT_SHARED, usedOf(GPU.gttUsed, GPU.gttTotal));
    m_stats->set(STAT_CLOCK, megahertz(GPU.clock));
    m_stats->set(STAT_MEMORY_CLOCK, megahertz(GPU.memoryClock));
    m_stats->set(STAT_TEMPERATURE, SAMPLE.temperature ? Info::readableTemperature(*SAMPLE.temperature) : std::string{UNKNOWN});
    m_stats->set(STAT_POWER, SAMPLE.power ? Info::readablePower(*SAMPLE.power) : std::string{UNKNOWN});
    m_stats->set(STAT_FAN, SAMPLE.fan ? I18n::localize(I18n::TXT_KEY_RPM, {{"rpm", std::to_string(*SAMPLE.fan)}}) : std::string{UNKNOWN});
}
