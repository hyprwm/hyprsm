#include "SwapView.hpp"
#include "Details.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <format>
#include <optional>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;

// e.g. "3.4 GiB of 16.0 GiB"
static std::string usedOf(const Proc::SMemInfo& memory) {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_USED, {{"used", Info::readableSize(memory.swapTotal - memory.swapFree)}, {"total", Info::readableSize(memory.swapTotal)}});
}

// e.g. "zswap: 480 MiB compressed to 120 MiB (4.0×)", nothing if nothing is
static std::optional<std::string> compressed(std::string_view name, uint64_t original, uint64_t compressed) {
    if (original == 0 || compressed == 0)
        return std::nullopt;

    return I18n::localize(I18n::TXT_KEY_SWAP_COMPRESSED,
                          {
                              {"name", std::string{name}},
                              {"original", Info::readableSize(original)},
                              {"compressed", Info::readableSize(compressed)},
                              {"ratio", std::format("{:.1f}", sc<double>(original) / sc<double>(compressed))},
                          });
}

// hidden without text
static void setOptionalText(const SP<CTextElement>& element, std::optional<std::string> text) {
    if (element->visible() != text.has_value())
        element->setVisible(text.has_value());

    if (text)
        element->setText(std::move(*text));
}

CSwapView::CSwapView(SP<IBackend> backend, const CSampler& sampler) : m_backend(backend) {
    m_layout  = UI::detailsLayout();
    m_total   = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_graph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_maximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    m_used    = UI::detailsText(m_backend);
    m_zswap   = UI::detailsText(m_backend);
    m_zram    = UI::detailsText(m_backend);

    m_zswap->setVisible(false);
    m_zram->setVisible(false);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_total));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_SWAP), m_maximum, sampler.historySeconds()));
    m_layout->addChild(m_used);
    m_layout->addChild(m_zswap);
    m_layout->addChild(m_zram);
}

CSwapView::~CSwapView() = default;

std::string CSwapView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_SWAP);
}

std::string CSwapView::subtitle(const CSampler& sampler) const {
    const auto& MEMORY = sampler.latest().memory;
    return MEMORY ? usedOf(*MEMORY) : "";
}

const CHistory& CSwapView::history(const CSampler& sampler) const {
    return sampler.swapHistory();
}

double CSwapView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CSwapView::element() const {
    return m_layout;
}

void CSwapView::update(const CSampler& sampler) {
    const auto& MEMORY = sampler.latest().memory;
    if (!MEMORY)
        return;

    m_total->setText(Info::readableSize(MEMORY->swapTotal));
    m_maximum->setText(Info::readableSize(MEMORY->swapTotal));
    m_graph->setHistory(sampler.swapHistory());
    m_used->setText(usedOf(*MEMORY));

    const auto& ZRAM = sampler.latest().zram;
    setOptionalText(m_zswap, compressed("zswap", MEMORY->zswapStored, MEMORY->zswapPool));
    setOptionalText(m_zram, ZRAM ? compressed("zram", ZRAM->original, ZRAM->compressed) : std::nullopt);
}
