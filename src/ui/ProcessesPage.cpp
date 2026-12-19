#include "ProcessesPage.hpp"
#include "AppIcons.hpp"
#include "Heat.hpp"
#include "ProcessFilter.hpp"
#include "ProcessTable.hpp"

#include "../apps/Groups.hpp"
#include "../proc/Signal.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Input.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/element/Textbox.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

#include <xkbcommon/xkbcommon-keysyms.h>

using namespace Hyprtoolkit;

constexpr size_t GAP       = 4;
constexpr size_t SLICE_GAP = 16;
constexpr float  PADDING   = 4;

constexpr double SEARCH_WIDTH  = 400;
constexpr double SEARCH_HEIGHT = 30;

CProcessesPage::CProcessesPage(SP<IBackend> backend, WP<IWindow> window, WP<CSampler> sampler) : m_backend(backend), m_sampler(sampler) {
    const auto TITLE = [backend] {
        const auto WEAK = WP<IBackend>{backend};

        return CTextBuilder::begin()
            ->markup(false)
            ->async(false)
            ->fontSize({CFontSize::HT_FONT_H3})
            ->color([WEAK] { return WEAK->getPalette()->m_colors.text; })
            ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
            ->commence();
    };

    m_appsTitle       = TITLE();
    m_apps            = makeUnique<CProcessTable>(backend, window, makeShared<CAppIcons>(backend));
    m_backgroundTitle = TITLE();
    m_background      = makeUnique<CProcessTable>(backend, window);

    m_search = CTextboxBuilder::begin()
                   ->placeholder(I18n::localize(I18n::TXT_KEY_SEARCH_PROCESSES))
                   ->onTextEdited([this](SP<CTextboxElement>, const std::string& text) { setFilter(std::string{text}); })
                   ->multiline(false)
                   ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SEARCH_WIDTH, SEARCH_HEIGHT}})
                   ->commence();

    // in the middle of the page
    const auto SEARCH_ROW = CRowLayoutBuilder::begin()->justify(HT_LAYOUT_JUSTIFY_CENTER)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    SEARCH_ROW->addChild(m_search);

    m_layout =
        CColumnLayoutBuilder::begin()->gap(SLICE_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_layout->addChild(SEARCH_ROW);
    m_layout->addChild(half(m_appsTitle, m_apps, false));
    m_layout->addChild(half(m_backgroundTitle, m_background, true));

    // one selection across both. Keys act on it then, not on the search
    m_appsSelectedListener = m_apps->m_events.selected.listen([this] {
        m_background->clearSelection();
        m_search->focus(false);
    });

    m_backgroundSelectedListener = m_background->m_events.selected.listen([this] {
        m_apps->clearSelection();
        m_search->focus(false);
    });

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

void CProcessesPage::focusSearch() {
    m_search->focus();
}

void CProcessesPage::setColumns(const UI::CProcessColumns& columns) {
    m_apps->setColumns(columns);
    m_background->setColumns(columns);
}

void CProcessesPage::setFilter(std::string&& filter) {
    m_filter = std::move(filter);
    update();
}

bool CProcessesPage::handleKey(const Input::SKeyboardKeyEvent& event) {
    const auto SYM  = event.xkbKeysym;
    const auto UP   = SYM == XKB_KEY_Up || SYM == XKB_KEY_KP_Up;
    const auto DOWN = SYM == XKB_KEY_Down || SYM == XKB_KEY_KP_Down;

    // it's typed into, but the arrows go down to the list
    if (m_search->focused()) {
        if (SYM == XKB_KEY_Escape) {
            if (m_filter.empty())
                m_search->focus(false);
            else
                clearSearch();

            return true;
        }

        if (!UP && !DOWN)
            return false;

        m_search->focus(false);
    }

    if (UP || DOWN) {
        moveSelection(DOWN ? 1 : -1);
        return true;
    }

    if (SYM == XKB_KEY_Escape)
        return escape();

    const auto& TABLE = m_apps->hasSelection() ? m_apps : m_background;
    if (!TABLE->hasSelection())
        return false;

    if (SYM == XKB_KEY_Return || SYM == XKB_KEY_KP_Enter) {
        TABLE->activateSelection();
        return true;
    }

    if (SYM == XKB_KEY_Delete || SYM == XKB_KEY_KP_Delete) {
        // like from the menu, without asking
        const auto ACTION = (event.modMask & Input::HT_MODIFIER_SHIFT) ? &Proc::kill : &Proc::terminate;

        for (const auto PID : TABLE->selectedPids()) {
            ACTION(PID);
        }

        return true;
    }

    return false;
}

void CProcessesPage::moveSelection(int delta) {
    // in the order they're gone through in that direction. It stays in the second one once it's there
    const auto& FIRST  = delta > 0 ? m_apps : m_background;
    const auto& SECOND = delta > 0 ? m_background : m_apps;

    if (SECOND->hasSelection())
        SECOND->moveSelection(delta);
    else if (!FIRST->moveSelection(delta))
        SECOND->moveSelection(delta);
}

bool CProcessesPage::escape() {
    if (m_apps->hideDetails() || m_background->hideDetails())
        return true;

    if (m_apps->hasSelection() || m_background->hasSelection()) {
        m_apps->clearSelection();
        m_background->clearSelection();
        return true;
    }

    if (m_filter.empty())
        return false;

    clearSearch();
    return true;
}

void CProcessesPage::clearSearch() {
    // setting it isn't an edit
    m_search->setText("");
    setFilter("");
}

void CProcessesPage::setTitle(const SP<CTextElement>& title, std::string& shown, I18n::eTextKeys key, size_t count) {
    auto text = I18n::localize(key, {{"count", std::to_string(count)}});
    if (text == shown)
        return;

    shown = std::move(text);
    title->setText(shown);
}

UI::SHeatScale CProcessesPage::heatScale() const {
    const auto&    LATEST = m_sampler->latest();
    UI::SHeatScale scale  = {.memory = LATEST.memory ? LATEST.memory->total : 0};

    for (const auto& disk : m_sampler->disks()) {
        scale.diskThroughput += disk.rates.read + disk.rates.write;
        scale.diskActive = std::max(scale.diskActive, disk.rates.active);
    }

    return scale;
}

void CProcessesPage::update() {
    const auto& LATEST    = m_sampler->latest();
    auto        processes = LATEST.processes;

    if (!m_showKernelThreads)
        std::erase_if(processes, [](const auto& process) { return process.kernel; });

    auto groups     = Apps::groupApps(std::move(processes), LATEST.apps);
    auto background = Apps::groupByService(std::move(groups.rest));

    UI::filterGroups(groups.apps, m_filter, m_users);
    UI::filterGroups(background, m_filter, m_users);

    size_t backgroundCount = 0;
    for (const auto& group : background) {
        backgroundCount += group.processes.size();
    }

    setTitle(m_appsTitle, m_appsShown, I18n::TXT_KEY_APPS, groups.apps.size());
    setTitle(m_backgroundTitle, m_backgroundShown, I18n::TXT_KEY_BACKGROUND_PROCESSES, backgroundCount);

    const auto SCALE = heatScale();
    m_apps->setHeatScale(SCALE);
    m_background->setHeatScale(SCALE);
    m_apps->setUptime(LATEST.uptime);
    m_background->setUptime(LATEST.uptime);

    m_apps->setGroups(std::move(groups.apps));
    m_background->setGroups(std::move(background));
}
