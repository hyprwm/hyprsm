#include "DeviceButton.hpp"
#include "Details.hpp"
#include "Graph.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double HEIGHT        = 64;
constexpr float  PADDING       = 8;
constexpr size_t GAP           = 12;
constexpr double PREVIEW_WIDTH = 72;

// of the texts, what's left of the sidebar next to the preview
constexpr double MAX_TEXT_WIDTH = 156;

// of the preview's line, it's small
constexpr int PREVIEW_THICKNESS = 1;

// fading into it only fades, a transparent black would go dark on the way
static CHyprColor transparent(const CHyprColor& color) {
    return CHyprColor{sc<float>(color.r), sc<float>(color.g), sc<float>(color.b), 0.F};
}

CDeviceButton::CDeviceButton(SP<IBackend> backend, std::string&& title, std::function<void()>&& onClick) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([this, WEAK] -> CHyprColor {
                           const auto& COLORS = WEAK->getPalette()->m_colors;
                           return m_selected || m_hovered ? COLORS.alternateBase : transparent(COLORS.alternateBase);
                       })
                       ->borderColor([this, WEAK] -> CHyprColor {
                           const auto ACCENT = WEAK->getPalette()->m_colors.accent;
                           return m_selected ? ACCENT : transparent(ACCENT);
                       })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, HEIGHT}})
                       ->commence();

    const auto LAYOUT =
        CRowLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_CENTER)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    LAYOUT->setMargin(PADDING);

    m_graph = makeUnique<CGraph>(backend, PREVIEW_THICKNESS);

    const auto PREVIEW = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {PREVIEW_WIDTH, 1.0}})->commence();
    PREVIEW->addChild(m_graph->element());

    // cut with a "…" past what's left next to the preview
    const auto TITLE = UI::detailsText(WEAK, false, CFontSize::HT_FONT_H3);
    TITLE->rebuild()->text(std::move(title))->noEllipsize(false)->clampSize({MAX_TEXT_WIDTH, -1.0})->commence();

    m_subtitle = UI::detailsText(WEAK, true);
    m_subtitle->rebuild()->noEllipsize(false)->clampSize({MAX_TEXT_WIDTH, -1.0})->commence();

    const auto TEXTS = CColumnLayoutBuilder::begin()->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    TEXTS->addChild(TITLE);
    TEXTS->addChild(m_subtitle);

    LAYOUT->addChild(PREVIEW);
    LAYOUT->addChild(TEXTS);
    m_background->addChild(LAYOUT);

    m_background->setReceivesMouse(true);
    m_background->setPointerShape(HT_POINTER_POINTER);

    m_background->setMouseEnter([this](const Vector2D&) {
        m_hovered = true;
        m_background->refreshColors();
    });

    m_background->setMouseLeave([this] {
        m_hovered = false;
        m_background->refreshColors();
    });

    m_background->setMouseButton([onClick = std::move(onClick)](Input::eMouseButton button, bool down) {
        if (button == Input::MOUSE_BUTTON_LEFT && down)
            onClick();
    });
}

CDeviceButton::~CDeviceButton() = default;

SP<IElement> CDeviceButton::element() const {
    return m_background;
}

void CDeviceButton::setSubtitle(std::string&& subtitle) {
    if (subtitle == m_shownSubtitle)
        return;

    m_shownSubtitle = std::move(subtitle);
    m_subtitle->setText(m_shownSubtitle);
}

void CDeviceButton::setHistory(const CHistory& history, double maximum) {
    m_graph->setHistories({std::cref(history)}, maximum);
}

void CDeviceButton::setSelected(bool selected) {
    if (selected == m_selected)
        return;

    m_selected = selected;
    m_background->refreshColors();
}
