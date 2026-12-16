#include "ProcessesPage.hpp"
#include "ProcessTable.hpp"

#include "../apps/Groups.hpp"
#include "../sampler/Sampler.hpp"

using namespace Hyprtoolkit;

CProcessesPage::CProcessesPage(SP<IBackend> backend, WP<IWindow> window, WP<CSampler> sampler) : m_sampler(sampler) {
    m_table = makeUnique<CProcessTable>(backend, window);

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CProcessesPage::~CProcessesPage() = default;

SP<IElement> CProcessesPage::element() const {
    return m_table->element();
}

void CProcessesPage::setShowKernelThreads(bool show) {
    m_showKernelThreads = show;
    update();
}

void CProcessesPage::update() {
    auto processes = m_sampler->latest().processes;

    if (!m_showKernelThreads)
        std::erase_if(processes, [](const auto& process) { return process.kernel; });

    m_table->setGroups(Apps::groupByName(std::move(processes)));
}
