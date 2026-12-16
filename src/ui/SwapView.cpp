#include "SwapView.hpp"
#include "Details.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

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

CSwapView::CSwapView(SP<IBackend> backend, const CSampler& sampler) : m_backend(backend) {
    m_layout  = UI::detailsLayout();
    m_total   = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_graph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_maximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    m_used    = UI::detailsText(m_backend);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_total));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_SWAP), m_maximum, sampler.swapHistory().length()));
    m_layout->addChild(m_used);
}

CSwapView::~CSwapView() = default;

std::string CSwapView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_SWAP);
}

bool CSwapView::available(const CSampler& sampler) const {
    const auto& MEMORY = sampler.latest().memory;
    return MEMORY && MEMORY->swapTotal > 0;
}

std::string CSwapView::subtitle(const CSampler& sampler) const {
    const auto& MEMORY = sampler.latest().memory;
    return MEMORY ? usedOf(*MEMORY) : "";
}

const CHistory& CSwapView::history(const CSampler& sampler) const {
    return sampler.swapHistory();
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
}
