#include "ProcessRow.hpp"
#include "AppIcons.hpp"
#include "Heat.hpp"
#include "Shorten.hpp"

#include "../info/Readable.hpp"
#include "../proc/ProcessDetails.hpp"
#include "../proc/ProcessList.hpp"

#include <array>
#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Image.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// in characters, some processes have a whole command line as their name
constexpr size_t MAX_NAME_LENGTH = 48;

// of the arrow, and of what a process in a group is moved by
constexpr double LEAD_WIDTH = 16;

constexpr double ICON_SIZE = 16;
constexpr size_t NAME_GAP  = 6;

// what's not known
constexpr std::string_view UNKNOWN = "—";

// they're tinted by how much of the system they take
constexpr std::array HEAT_COLUMNS = {UI::PROCESS_COLUMN_CPU, UI::PROCESS_COLUMN_MEMORY, UI::PROCESS_COLUMN_DISK, UI::PROCESS_COLUMN_GPU};

// of the text color, so it works with light and dark ones
constexpr float STRIPE = 0.03F;

// of the accent, the text has to be readable over it
constexpr float         SELECTED = 0.3F;

static SP<CTextElement> text(const WP<IBackend>& backend) {
    return CTextBuilder::begin()
        ->markup(false)
        ->async(false)
        ->color([backend] { return backend->getPalette()->m_colors.text; })
        ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
        ->noEllipsize(true)
        ->commence();
}

CProcessRow::CProcessRow(SP<IBackend> backend, bool withIcon, std::function<void()> onClick, std::function<void()> onMenu) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([this, WEAK] -> CHyprColor {
                           const auto& COLORS = WEAK->getPalette()->m_colors;

                           if (m_selected)
                               return CHyprColor{sc<float>(COLORS.accent.r), sc<float>(COLORS.accent.g), sc<float>(COLORS.accent.b), SELECTED};

                           // every other one is a bit different, so they're easier to follow
                           if (m_hovered)
                               return COLORS.alternateBase;

                           return m_striped ? CHyprColor{sc<float>(COLORS.text.r), sc<float>(COLORS.text.g), sc<float>(COLORS.text.b), STRIPE} : CHyprColor{0, 0, 0, 0};
                       })
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, UI::PROCESS_ROW_HEIGHT}})
                       ->commence();

    const auto LAYOUT = CRowLayoutBuilder::begin()->gap(UI::PROCESS_COLUMN_GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    LAYOUT->setMargin(UI::PROCESS_ROW_PADDING);

    for (size_t column = 0; column < m_cells.size(); ++column) {
        m_cells[column] = text(WEAK);
    }

    m_indent = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {LEAD_WIDTH, 1.0}})->commence();
    m_indent->setVisible(false);

    m_lead = text(WEAK);

    const auto LEAD =
        CRowLayoutBuilder::begin()->align(HT_LAYOUT_ALIGN_CENTER)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {LEAD_WIDTH, 1.0}})->commence();
    LEAD->addChild(m_lead);

    const auto NAME =
        CRowLayoutBuilder::begin()->gap(NAME_GAP)->align(HT_LAYOUT_ALIGN_CENTER)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_PERCENT, {1.0, 1.0}})->commence();
    NAME->addChild(m_indent);
    NAME->addChild(LEAD);

    if (withIcon) {
        m_iconSlot = CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {ICON_SIZE, ICON_SIZE}})->commence();
        NAME->addChild(m_iconSlot);
    }

    NAME->addChild(m_cells[UI::PROCESS_COLUMN_NAME]);

    for (size_t column = 0; column < m_cells.size(); ++column) {
        m_columnCells[column] = UI::processCell(sc<UI::eProcessColumn>(column), column == UI::PROCESS_COLUMN_NAME ? SP<IElement>{NAME} : SP<IElement>{m_cells[column]});
        m_columnCells[column]->setVisible(m_columns.test(column));
        LAYOUT->addChild(m_columnCells[column]);
    }

    // under the text, as tall as the row
    for (const auto COLUMN : HEAT_COLUMNS) {
        m_heat[COLUMN] = CRectangleBuilder::begin()
                             ->color([this, COLUMN] { return m_heatColors[COLUMN].value_or(CHyprColor{0, 0, 0, 0}); })
                             ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {0.0, 1.0}})
                             ->commence();
        m_heat[COLUMN]->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
        m_heat[COLUMN]->setPositionFlag(IElement::HT_POSITION_FLAG_RIGHT, true);
        m_heat[COLUMN]->animateColor(SNoAnimation{});
        m_background->addChild(m_heat[COLUMN]);
    }

    placeHeat();

    m_background->addChild(LAYOUT);
    m_background->setPositionMode(IElement::HT_POSITION_ABSOLUTE);

    // they're moved around and hovered over a lot, fading would flash all over the list
    m_background->animateColor(SNoAnimation{});

    m_background->setReceivesMouse(true);

    m_background->setMouseEnter([this](const Vector2D&) {
        m_hovered = true;
        m_background->refreshColors();
    });

    m_background->setMouseLeave([this] {
        m_hovered = false;
        m_background->refreshColors();
    });

    m_background->setMouseButton([onClick = std::move(onClick), onMenu = std::move(onMenu)](Input::eMouseButton button, bool down) {
        if (!down)
            return;

        if (button == Input::MOUSE_BUTTON_LEFT)
            onClick();
        else if (button == Input::MOUSE_BUTTON_RIGHT)
            onMenu();
    });
}

SP<IElement> CProcessRow::element() const {
    return m_background;
}

void CProcessRow::setColumns(const UI::CProcessColumns& columns) {
    if (columns == m_columns)
        return;

    m_columns = columns;

    for (size_t column = 0; column < m_columnCells.size(); ++column) {
        m_columnCells[column]->setVisible(m_columns.test(column));
    }

    placeHeat();
}

void CProcessRow::placeHeat() {
    for (const auto COLUMN : HEAT_COLUMNS) {
        m_heat[COLUMN]->setVisible(m_columns.test(COLUMN));

        if (!m_columns.test(COLUMN))
            continue;

        const auto SPAN = UI::processColumnSpan(COLUMN, m_columns);
        m_heat[COLUMN]->rebuild()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {SPAN.width, 1.0}})->commence();
        m_heat[COLUMN]->setAbsolutePosition({-SPAN.right, 0.0});
    }
}

void CProcessRow::showProcess(const Proc::SProcessUsage& process, const std::string& user, bool inGroup, const UI::SHeatScale& scale, std::optional<double> uptime) {
    show(process, user, scale, uptime);

    setText(m_lead, m_shownLead, "");
    setCell(UI::PROCESS_COLUMN_PID, std::to_string(process.pid));

    if (m_indent->visible() != inGroup)
        m_indent->setVisible(inGroup);
}

void CProcessRow::showGroup(const Proc::SProcessUsage& summary, const std::string& user, size_t count, bool expanded, const UI::SHeatScale& scale, std::optional<double> uptime) {
    show(summary, user, scale, uptime);

    setText(m_lead, m_shownLead, expanded ? "▾" : "▸");

    // there's more than one
    setCell(UI::PROCESS_COLUMN_PID, std::format("({})", count));

    if (m_indent->visible())
        m_indent->setVisible(false);
}

void CProcessRow::show(const Proc::SProcessUsage& process, const std::string& user, const UI::SHeatScale& scale, std::optional<double> uptime) {
    const auto STARTED = Proc::jiffiesToSeconds(process.startTime);

    setCell(UI::PROCESS_COLUMN_NAME, UI::shorten(process.name, MAX_NAME_LENGTH));
    setCell(UI::PROCESS_COLUMN_USER, std::string{user});
    setCell(UI::PROCESS_COLUMN_NICE, std::to_string(process.nice));
    setCell(UI::PROCESS_COLUMN_THREADS, std::to_string(process.threads));
    setCell(UI::PROCESS_COLUMN_RUNNING_FOR, uptime && *uptime >= STARTED ? Info::readableDuration(*uptime - STARTED) : std::string{UNKNOWN});
    setCell(UI::PROCESS_COLUMN_CPU, Info::readablePercent(process.cpu));
    setCell(UI::PROCESS_COLUMN_MEMORY, Info::readableSize(process.memory));
    setCell(UI::PROCESS_COLUMN_SWAP, Info::readableSize(process.swap));

    // someone else's can't be looked into, and most don't use a gpu
    setCell(UI::PROCESS_COLUMN_DISK, process.disk ? Info::readableByteRate(*process.disk) : std::string{UNKNOWN});
    setCell(UI::PROCESS_COLUMN_GPU, process.gpu ? Info::readablePercent(*process.gpu) : std::string{});

    for (const auto COLUMN : HEAT_COLUMNS) {
        const auto HEAT = UI::heat(COLUMN, process, scale);
        setHeat(COLUMN, HEAT ? UI::heatColor(*HEAT) : std::nullopt);
    }
}

void CProcessRow::setHeat(UI::eProcessColumn column, std::optional<CHyprColor> color) {
    if (m_heatColors[column] == color)
        return;

    m_heatColors[column] = color;
    m_heat[column]->refreshColors();
}

void CProcessRow::setIcon(SP<SAppIcon> icon) {
    // a new one is loaded again
    if (!m_iconSlot || icon == m_icon)
        return;

    m_icon = std::move(icon);
    m_iconSlot->clearChildren();

    if (!m_icon)
        return;

    auto builder = CImageBuilder::begin()->fitMode(IMAGE_FIT_MODE_CONTAIN)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}});

    if (m_icon->system)
        builder->icon(m_icon->system);
    else
        builder->path(std::string{m_icon->path});

    m_iconSlot->addChild(builder->commence());
}

void CProcessRow::setPlace(double y, bool striped) {
    // every move is another layout
    if (m_y != y) {
        m_y = y;
        m_background->setAbsolutePosition({0.0, y});
    }

    if (m_striped == striped)
        return;

    m_striped = striped;
    m_background->refreshColors();
}

void CProcessRow::setSelected(bool selected) {
    if (m_selected == selected)
        return;

    m_selected = selected;
    m_background->refreshColors();
}

void CProcessRow::setText(const SP<CTextElement>& element, std::string& shown, std::string&& text) {
    if (shown == text)
        return;

    shown = std::move(text);
    element->setText(shown);
}

void CProcessRow::setCell(UI::eProcessColumn column, std::string&& text) {
    // they're set again once they're shown
    if (!m_columns.test(column))
        return;

    setText(m_cells[column], m_shown[column], std::move(text));
}
