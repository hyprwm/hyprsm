#include "MainWindow.hpp"
#include "AboutWindow.hpp"
#include "ProcessesPage.hpp"
#include "Tabs.hpp"
#include "UtilizationPage.hpp"

#include "../i18n/Engine.hpp"

#include <array>
#include <format>
#include <vector>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Input.hpp>
#include <hyprtoolkit/element/Button.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/palette/Palette.hpp>
#include <hyprtoolkit/window/ContextMenu.hpp>
#include <hyprtoolkit/window/Window.hpp>

#include <xkbcommon/xkbcommon-keysyms.h>

using namespace Hyprtoolkit;

constexpr float  MARGIN           = 8;
constexpr double MENU_BUTTON_SIZE = 30;

// it was added first
constexpr size_t PROCESSES_TAB = 0;

// in ms, the ones to pick from
constexpr std::array INTERVALS = {500, 1000, 2000, 5000};

CMainWindow::CMainWindow(SP<IBackend> backend, WP<CSampler> sampler) : m_backend(backend) {
    m_window = CWindowBuilder::begin()->appTitle(I18n::localize(I18n::TXT_KEY_TITLE))->appClass("hyprsm")->preferredSize({960, 640})->commence();

    if (!m_window)
        return;

    const auto WEAK       = WP<IBackend>{backend};
    const auto BACKGROUND = CRectangleBuilder::begin()
                                ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                                ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                                ->commence();

    m_processesPage   = makeUnique<CProcessesPage>(backend, m_window, sampler);
    m_utilizationPage = makeUnique<CUtilizationPage>(backend, sampler);

    m_tabs = makeUnique<CTabs>(backend);
    m_tabs->element()->setMargin(MARGIN);
    m_tabs->add(I18n::localize(I18n::TXT_KEY_TAB_PROCESSES), m_processesPage->element());
    m_tabs->add(I18n::localize(I18n::TXT_KEY_TAB_UTILIZATION), m_utilizationPage->element());

    // over the end of the tab bar
    const auto MENU_BUTTON = CButtonBuilder::begin()
                                 ->label("⋯")
                                 ->markup(false)
                                 ->noBorder(true)
                                 ->onMainClick([this](SP<CButtonElement>) { openMenu(); })
                                 ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {MENU_BUTTON_SIZE, MENU_BUTTON_SIZE}})
                                 ->commence();
    MENU_BUTTON->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    MENU_BUTTON->setPositionFlag(IElement::HT_POSITION_FLAG_RIGHT, true);
    MENU_BUTTON->setPositionFlag(IElement::HT_POSITION_FLAG_TOP, true);
    MENU_BUTTON->setAbsolutePosition({-MARGIN, MARGIN});

    m_menu = CContextMenuBuilder::begin()->commence();

    m_listeners.closeRequest = m_window->m_events.closeRequest.listen([this] { m_events.closed.emit(); });

    // before the focused element, so it doesn't type the f
    m_window->setKeyFilter([this](const Input::SKeyboardKeyEvent& event) {
        if (!event.down)
            return false;

        if ((event.modMask & Input::HT_MODIFIER_CTRL) && (event.xkbKeysym == XKB_KEY_f || event.xkbKeysym == XKB_KEY_F)) {
            m_tabs->show(PROCESSES_TAB);
            m_processesPage->focusSearch();
            return true;
        }

        // the rest is only of the processes
        return m_tabs->shown() == PROCESSES_TAB && m_processesPage->handleKey(event);
    });

    m_window->m_rootElement->addChild(BACKGROUND);
    BACKGROUND->addChild(m_tabs->element());
    BACKGROUND->addChild(MENU_BUTTON);
}

CMainWindow::~CMainWindow() {
    if (m_window)
        m_window->close();
}

bool CMainWindow::open() {
    if (!m_window)
        return false;

    m_window->open();
    return true;
}

void CMainWindow::openMenu() {
    const auto                        KERNEL_THREADS     = m_showKernelThreads ? I18n::TXT_KEY_MENU_HIDE_KERNEL : I18n::TXT_KEY_MENU_SHOW_KERNEL;
    const auto                        VIRTUAL_INTERFACES = m_showVirtualInterfaces ? I18n::TXT_KEY_MENU_HIDE_VIRTUAL : I18n::TXT_KEY_MENU_SHOW_VIRTUAL;

    std::vector<SP<CContextMenuItem>> items = {
        CContextMenuItemBuilder::begin()
            ->name(I18n::localize(KERNEL_THREADS))
            ->onActivated([this](SP<CContextMenuItem>) {
                m_showKernelThreads = !m_showKernelThreads;
                m_processesPage->setShowKernelThreads(m_showKernelThreads);
            })
            ->commence(),
        CContextMenuItemBuilder::begin()
            ->name(I18n::localize(VIRTUAL_INTERFACES))
            ->onActivated([this](SP<CContextMenuItem>) {
                m_showVirtualInterfaces = !m_showVirtualInterfaces;
                m_utilizationPage->setShowVirtualInterfaces(m_showVirtualInterfaces);
            })
            ->commence(),
        CContextMenuItem::separator(),
    };

    // the name can't be hidden, it's what everything else is of
    for (size_t i = UI::PROCESS_COLUMN_NAME + 1; i < UI::PROCESS_COLUMN_COUNT; ++i) {
        const auto LABEL = I18n::localize(I18n::TXT_KEY_MENU_COLUMN, {{"column", UI::processColumnTitle(sc<UI::eProcessColumn>(i))}});

        items.emplace_back(CContextMenuItemBuilder::begin()
                               ->name(m_columns.test(i) ? "✓ " + LABEL : std::string{LABEL})
                               ->onActivated([this, i](SP<CContextMenuItem>) {
                                   m_columns.flip(i);
                                   m_processesPage->setColumns(m_columns);
                               })
                               ->commence());
    }

    items.emplace_back(CContextMenuItem::separator());

    for (const auto INTERVAL : INTERVALS) {
        // e.g. "✓ Update every 1 s" for the one in use
        const auto LABEL = I18n::localize(I18n::TXT_KEY_MENU_INTERVAL, {{"interval", std::format("{:g} s", INTERVAL / 1000.0)}});

        items.emplace_back(CContextMenuItemBuilder::begin()
                               ->name(INTERVAL == m_interval ? "✓ " + LABEL : std::string{LABEL})
                               ->onActivated([this, INTERVAL](SP<CContextMenuItem>) { pickInterval(INTERVAL); })
                               ->commence());
    }

    items.emplace_back(CContextMenuItem::separator());
    items.emplace_back(CContextMenuItemBuilder::begin()->name(I18n::localize(I18n::TXT_KEY_MENU_ABOUT))->onActivated([this](SP<CContextMenuItem>) { showAbout(); })->commence());

    m_menu->rebuild()->items(std::move(items))->commence();
    m_menu->open(m_window, m_window->cursorPos());
}

void CMainWindow::pickInterval(int interval) {
    m_interval = interval;

    // the sampler starts over first, then the graphs span the new time
    m_events.intervalPicked.emit(interval);
    m_utilizationPage->rebuild();
}

void CMainWindow::showAbout() {
    // it can't be brought up again, there's only one
    if (m_about)
        return;

    m_about = makeUnique<CAboutWindow>(m_backend.lock());

    // not from its own handler
    m_about->m_events.closed.listenStatic([this] { m_backend->addIdle([this] { m_about.reset(); }); });

    if (!m_about->open())
        m_about.reset();
}
