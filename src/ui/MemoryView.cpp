#include "MemoryView.hpp"
#include "CompositionBar.hpp"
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
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;

// what's not known, e.g. on kernels without pressure
constexpr std::string_view UNKNOWN = "—";

// of the accent, for what can be dropped
constexpr float CACHED_ALPHA = 0.45F;

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_IN_USE = 0,
    STAT_AVAILABLE,
    STAT_COMMITTED,
    STAT_CACHED,
    STAT_MODIFIED,
    STAT_SHARED,
    STAT_KERNEL_RECLAIMABLE,
    STAT_KERNEL_UNRECLAIMABLE,
    STAT_STALLED,
};

// e.g. "3.4 GiB of 16.0 GiB"
static std::string usedOf(uint64_t used, uint64_t total) {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_USED, {{"used", Info::readableSize(used)}, {"total", Info::readableSize(total)}});
}

static double fraction(uint64_t part, uint64_t whole) {
    return whole == 0 ? 0 : sc<double>(part) / sc<double>(whole);
}

UI::SMemoryComposition UI::memoryComposition(const Proc::SMemInfo& memory) {
    // what's dropped or written isn't in use, but the counts aren't read at the exact same moment
    const auto CACHED   = std::min(memory.cached, memory.total - std::min(memory.free, memory.total));
    const auto MODIFIED = std::min(memory.modified, CACHED);
    const auto FREE     = std::min(memory.free, memory.total);

    return {
        .inUse    = memory.total - FREE - CACHED,
        .modified = MODIFIED,
        .cached   = CACHED - MODIFIED,
        .free     = FREE,
    };
}

CMemoryView::CMemoryView(SP<IBackend> backend, const CSampler& sampler) : m_backend(backend) {
    const auto WEAK = m_backend;

    m_layout  = UI::detailsLayout();
    m_total   = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_graph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_maximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);

    m_composition = makeUnique<CCompositionBar>(backend,
                                                std::vector<CCompositionBar::SPart>{
                                                    {
                                                        .name  = I18n::localize(I18n::TXT_KEY_STAT_IN_USE),
                                                        .color = [WEAK] { return WEAK->getPalette()->m_colors.accent; },
                                                    },
                                                    {
                                                        .name  = I18n::localize(I18n::TXT_KEY_STAT_MODIFIED),
                                                        .color = [WEAK] { return WEAK->getPalette()->m_colors.accentSecondary; },
                                                    },
                                                    {
                                                        .name = I18n::localize(I18n::TXT_KEY_STAT_CACHED),
                                                        .color =
                                                            [WEAK] {
                                                                const auto ACCENT = WEAK->getPalette()->m_colors.accent;
                                                                return CHyprColor{sc<float>(ACCENT.r), sc<float>(ACCENT.g), sc<float>(ACCENT.b), CACHED_ALPHA};
                                                            },
                                                    },
                                                    {
                                                        // what the bar is behind it, so it shows in the legend
                                                        .name  = I18n::localize(I18n::TXT_KEY_STAT_FREE),
                                                        .color = [WEAK] { return WEAK->getPalette()->m_colors.background; },
                                                    },
                                                });

    m_stats = makeUnique<CStats>(backend,
                                 std::vector<std::string>{
                                     I18n::localize(I18n::TXT_KEY_STAT_IN_USE),
                                     I18n::localize(I18n::TXT_KEY_STAT_AVAILABLE),
                                     I18n::localize(I18n::TXT_KEY_STAT_COMMITTED),
                                     I18n::localize(I18n::TXT_KEY_STAT_CACHED),
                                     I18n::localize(I18n::TXT_KEY_STAT_MODIFIED),
                                     I18n::localize(I18n::TXT_KEY_STAT_SHARED),
                                     I18n::localize(I18n::TXT_KEY_STAT_KERNEL_RECLAIMABLE),
                                     I18n::localize(I18n::TXT_KEY_STAT_KERNEL_UNRECLAIMABLE),
                                     I18n::localize(I18n::TXT_KEY_STAT_STALLED),
                                 },
                                 STAT_COLUMNS);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_total));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_MEMORY), m_maximum, sampler.memoryHistory().length()));
    m_layout->addChild(m_composition->element());
    m_layout->addChild(m_stats->element());
}

CMemoryView::~CMemoryView() = default;

std::string CMemoryView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_MEMORY);
}

std::string CMemoryView::subtitle(const CSampler& sampler) const {
    const auto& MEMORY = sampler.latest().memory;
    if (!MEMORY || MEMORY->total == 0)
        return "";

    const auto USED = MEMORY->total - MEMORY->available;
    return std::format("{} ({})", usedOf(USED, MEMORY->total), Info::readablePercent(fraction(USED, MEMORY->total)));
}

const CHistory& CMemoryView::history(const CSampler& sampler) const {
    return sampler.memoryHistory();
}

double CMemoryView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CMemoryView::element() const {
    return m_layout;
}

void CMemoryView::update(const CSampler& sampler) {
    const auto& MEMORY = sampler.latest().memory;
    if (!MEMORY)
        return;

    const auto COMPOSITION = UI::memoryComposition(*MEMORY);

    m_total->setText(Info::readableSize(MEMORY->total));
    m_maximum->setText(Info::readableSize(MEMORY->total));
    m_graph->setHistory(sampler.memoryHistory());

    m_composition->set({
        fraction(COMPOSITION.inUse, MEMORY->total),
        fraction(COMPOSITION.modified, MEMORY->total),
        fraction(COMPOSITION.cached, MEMORY->total),
        fraction(COMPOSITION.free, MEMORY->total),
    });

    m_stats->set(STAT_IN_USE, Info::readableSize(MEMORY->total - MEMORY->available));
    m_stats->set(STAT_AVAILABLE, Info::readableSize(MEMORY->available));
    m_stats->set(STAT_COMMITTED, std::format("{} / {}", Info::readableSize(MEMORY->committed), Info::readableSize(MEMORY->commitLimit)));
    m_stats->set(STAT_CACHED, Info::readableSize(MEMORY->cached));
    m_stats->set(STAT_MODIFIED, Info::readableSize(MEMORY->modified));
    m_stats->set(STAT_SHARED, Info::readableSize(MEMORY->shared));
    m_stats->set(STAT_KERNEL_RECLAIMABLE, Info::readableSize(MEMORY->kernelReclaimable));
    m_stats->set(STAT_KERNEL_UNRECLAIMABLE, Info::readableSize(MEMORY->kernelUnreclaimable));

    // e.g. when it has to swap
    const auto& PRESSURE = sampler.latest().memoryPressure;
    m_stats->set(STAT_STALLED, PRESSURE ? Info::readablePercent(PRESSURE->some) : std::string{UNKNOWN});
}
