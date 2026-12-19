#include "AboutWindow.hpp"

#include "../i18n/Engine.hpp"

#include <BuildInfo.hpp>

#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Button.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>
#include <hyprtoolkit/window/Window.hpp>

using namespace Hyprtoolkit;

constexpr Hyprutils::Math::Vector2D SIZE          = {360, 280};
constexpr size_t                    GAP           = 6;
constexpr float                     PADDING       = 16;
constexpr double                    BUTTON_WIDTH  = 96;
constexpr double                    BUTTON_HEIGHT = 30;

CAboutWindow::CAboutWindow(SP<IBackend> backend) : m_backend(backend) {
    // as big as it gets, compositors usually float those
    m_window = CWindowBuilder::begin()->appTitle(I18n::localize(I18n::TXT_KEY_MENU_ABOUT))->appClass("hyprsm")->preferredSize(SIZE)->minSize(SIZE)->maxSize(SIZE)->commence();

    if (!m_window)
        return;

    const auto WEAK       = WP<IBackend>{backend};
    const auto BACKGROUND = CRectangleBuilder::begin()
                                ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                                ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                                ->commence();

    const auto LAYOUT =
        CColumnLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_CENTER)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    LAYOUT->setMargin(PADDING);

    const auto NAME = CTextBuilder::begin()
                          ->text("hyprsm")
                          ->markup(false)
                          ->async(false)
                          ->fontSize({CFontSize::HT_FONT_H1})
                          ->color([WEAK] { return WEAK->getPalette()->m_colors.text; })
                          ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                          ->commence();
    LAYOUT->addChild(NAME);

    addLine(LAYOUT, I18n::localize(I18n::TXT_KEY_TITLE), true);
    addLine(LAYOUT, I18n::localize(I18n::TXT_KEY_ABOUT_VERSION, {{"version", HYPRSM_VERSION}}), false);

    // a build from outside of git doesn't know
    if (!std::string_view{HYPRSM_COMMIT}.empty())
        addLine(LAYOUT, I18n::localize(I18n::TXT_KEY_ABOUT_COMMIT, {{"commit", HYPRSM_COMMIT}, {"date", HYPRSM_COMMIT_DATE}}), false);

    addLine(LAYOUT,
            I18n::localize(I18n::TXT_KEY_ABOUT_BUILT_AGAINST, {{"libraries", std::format("hyprtoolkit {}, hyprutils {}", HYPRSM_HYPRTOOLKIT_VERSION, HYPRSM_HYPRUTILS_VERSION)}}),
            true);
    addLine(LAYOUT, I18n::localize(I18n::TXT_KEY_ABOUT_COMPILER, {{"compiler", HYPRSM_COMPILER}}), true);

    // pushes the button to the bottom
    const auto SPACER = CNullBuilder::begin()->commence();
    SPACER->setGrow(true);
    LAYOUT->addChild(SPACER);

    LAYOUT->addChild(CButtonBuilder::begin()
                         ->label(I18n::localize(I18n::TXT_KEY_CLOSE))
                         ->markup(false)
                         ->onMainClick([this](SP<CButtonElement>) { m_events.closed.emit(); })
                         ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {BUTTON_WIDTH, BUTTON_HEIGHT}})
                         ->commence());

    m_closeRequestListener = m_window->m_events.closeRequest.listen([this] { m_events.closed.emit(); });

    BACKGROUND->addChild(LAYOUT);
    m_window->m_rootElement->addChild(BACKGROUND);
}

CAboutWindow::~CAboutWindow() {
    if (m_window)
        m_window->close();
}

bool CAboutWindow::open() {
    if (!m_window)
        return false;

    m_window->open();
    return true;
}

void CAboutWindow::addLine(const SP<CColumnLayoutElement>& layout, std::string&& text, bool dim) const {
    const auto WEAK = m_backend;

    layout->addChild(CTextBuilder::begin()
                         ->text(std::move(text))
                         ->markup(false)
                         ->async(false)
                         ->align(HT_FONT_ALIGN_CENTER)
                         ->color([WEAK, dim] {
                             const auto TEXT = WEAK->getPalette()->m_colors.text;
                             return dim ? TEXT.darken(0.3F) : TEXT;
                         })
                         ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                         ->commence());
}
