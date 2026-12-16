#include "MemoryView.hpp"
#include "Details.hpp"
#include "Graph.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT = 200;

// e.g. "3.4 GiB of 16.0 GiB"
static std::string usedOf(uint64_t used, uint64_t total) {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_USED, {{"used", Info::readableSize(used)}, {"total", Info::readableSize(total)}});
}

CMemoryView::CMemoryView(SP<IBackend> backend) : m_backend(backend) {
    m_layout = UI::detailsLayout();
    m_total  = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_graph  = makeUnique<CGraph>(backend);
    m_used   = UI::detailsText(m_backend);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_total));
    m_layout->addChild(UI::graphBox(m_graph, GRAPH_HEIGHT));
    m_layout->addChild(m_used);
}

CMemoryView::~CMemoryView() = default;

std::string CMemoryView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_MEMORY);
}

bool CMemoryView::available(const CSampler& sampler) const {
    return true;
}

std::string CMemoryView::subtitle(const CSampler& sampler) const {
    const auto& MEMORY = sampler.latest().memory;
    if (!MEMORY || MEMORY->total == 0)
        return "";

    const auto USED = MEMORY->total - MEMORY->available;
    return std::format("{} ({})", usedOf(USED, MEMORY->total), Info::readablePercent(sc<double>(USED) / sc<double>(MEMORY->total)));
}

const CHistory& CMemoryView::history(const CSampler& sampler) const {
    return sampler.memoryHistory();
}

SP<IElement> CMemoryView::element() const {
    return m_layout;
}

void CMemoryView::update(const CSampler& sampler) {
    const auto& MEMORY = sampler.latest().memory;
    if (!MEMORY)
        return;

    m_total->setText(Info::readableSize(MEMORY->total));
    m_graph->setHistory(sampler.memoryHistory());
    m_used->setText(usedOf(MEMORY->total - MEMORY->available, MEMORY->total));
}
