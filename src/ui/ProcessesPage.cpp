#include "ProcessesPage.hpp"
#include "AppIcons.hpp"
#include "ProcessTable.hpp"

#include "../apps/Groups.hpp"
#include "../sampler/Sampler.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr size_t GAP       = 4;
constexpr size_t SLICE_GAP = 16;
constexpr float  PADDING   = 4;

CProcessesPage::CProcessesPage(SP<IBackend> backend, WP<IWindow> window, WP<CSampler> sampler) : m_backend(backend), m_sampler(sampler) {
    const auto TITLE = [backend] {
        const auto WEAK = WP<IBackend>{backend};

        return CTextBuilder::begin()
            ->markup(false)
            ->fontSize({CFontSize::HT_FONT_H3})
            ->color([WEAK] { return WEAK->getPalette()->m_colors.text; })
            ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
            ->commence();
    };

    m_appsTitle       = TITLE();
    m_apps            = makeUnique<CProcessTable>(backend, window, makeShared<CAppIcons>(backend));
    m_backgroundTitle = TITLE();
    m_background      = makeUnique<CProcessTable>(backend, window);

    m_layout = CColumnLayoutBuilder::begin()->gap(SLICE_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_layout->addChild(half(m_appsTitle, m_apps, false));
    m_layout->addChild(half(m_backgroundTitle, m_background, true));

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CProcessesPage::~CProcessesPage() = default;

SP<IElement> CProcessesPage::element() const {
    return m_layout;
}

SP<IElement> CProcessesPage::half(const SP<CTextElement>& title, const UP<CProcessTable>& table, bool rest) const {
    // only the first growing one would grow, so the first is a half, and the second whatever's left
    const auto HALF = CColumnLayoutBuilder::begin()
                          ->gap(GAP)
                          ->align(HT_LAYOUT_ALIGN_START)
                          ->size(rest ? CDynamicSize{CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, 0.0}} :
                                        CDynamicSize{CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1.0, 0.5}})
                          ->commence();
    HALF->setGrow(rest);
    HALF->setMargin(PADDING);

    HALF->addChild(title);
    HALF->addChild(table->element());
    return HALF;
}

void CProcessesPage::setShowKernelThreads(bool show) {
    m_showKernelThreads = show;
    update();
}

void CProcessesPage::setTitle(const SP<CTextElement>& title, std::string& shown, I18n::eTextKeys key, size_t count) {
    auto text = I18n::localize(key, {{"count", std::to_string(count)}});
    if (text == shown)
        return;

    shown = std::move(text);
    title->setText(shown);
}

void CProcessesPage::update() {
    const auto& LATEST    = m_sampler->latest();
    auto        processes = LATEST.processes;

    if (!m_showKernelThreads)
        std::erase_if(processes, [](const auto& process) { return process.kernel; });

    auto groups = Apps::groupApps(std::move(processes), LATEST.apps);

    setTitle(m_appsTitle, m_appsShown, I18n::TXT_KEY_APPS, groups.apps.size());
    setTitle(m_backgroundTitle, m_backgroundShown, I18n::TXT_KEY_BACKGROUND_PROCESSES, groups.rest.size());

    m_apps->setGroups(std::move(groups.apps));
    m_background->setGroups(Apps::groupByName(std::move(groups.rest)));
}
