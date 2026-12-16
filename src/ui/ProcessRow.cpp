#include "ProcessRow.hpp"
#include "Shorten.hpp"

#include "../info/Readable.hpp"
#include "../proc/ProcessList.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr size_t GAP     = 12;
constexpr float  PADDING = 4;

// in characters, some processes have a whole command line as their name
constexpr size_t MAX_NAME_LENGTH = 48;
// of the text color, so it works with light and dark ones
constexpr float STRIPE = 0.03F;

CProcessRow::CProcessRow(SP<IBackend> backend, std::function<void(int32_t, const std::string&)> onMenu) {
    const auto WEAK = WP<IBackend>{backend};

    m_background =
        CRectangleBuilder::begin()
            ->color([this, WEAK] -> CHyprColor {
                const auto& COLORS = WEAK->getPalette()->m_colors;

                // every other one is a bit different, so they're easier to follow
                if (m_hovered)
                    return COLORS.alternateBase;

                return m_index.value_or(0) % 2 == 1 ? CHyprColor{sc<float>(COLORS.text.r), sc<float>(COLORS.text.g), sc<float>(COLORS.text.b), STRIPE} : CHyprColor{0, 0, 0, 0};
            })
            ->rounding(backend->getPalette()->m_vars.smallRounding)
            ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, UI::PROCESS_ROW_HEIGHT}})
            ->commence();

    const auto LAYOUT = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    LAYOUT->setMargin(PADDING);

    for (size_t column = 0; column < m_cells.size(); ++column) {
        m_cells[column] = CTextBuilder::begin()
                              ->markup(false)
                              ->color([WEAK] { return WEAK->getPalette()->m_colors.text; })
                              ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                              ->noEllipsize(true)
                              ->commence();

        LAYOUT->addChild(UI::processCell(sc<UI::eProcessColumn>(column), m_cells[column]));
    }

    m_background->addChild(LAYOUT);
    m_background->setPositionMode(IElement::HT_POSITION_ABSOLUTE);

    m_background->setReceivesMouse(true);

    m_background->setMouseEnter([this](const Vector2D&) {
        m_hovered = true;
        m_background->refreshColors();
    });

    m_background->setMouseLeave([this] {
        m_hovered = false;
        m_background->refreshColors();
    });

    m_background->setMouseButton([this, onMenu = std::move(onMenu)](Input::eMouseButton button, bool down) {
        if (button == Input::MOUSE_BUTTON_RIGHT && down)
            onMenu(m_pid, m_shown[UI::PROCESS_COLUMN_NAME]);
    });
}

SP<IElement> CProcessRow::element() const {
    return m_background;
}

void CProcessRow::update(const Proc::SProcessUsage& process, const std::string& user) {
    m_pid = process.pid;

    setCell(UI::PROCESS_COLUMN_NAME, UI::shorten(process.name, MAX_NAME_LENGTH));
    setCell(UI::PROCESS_COLUMN_PID, std::to_string(process.pid));
    setCell(UI::PROCESS_COLUMN_USER, std::string{user});
    setCell(UI::PROCESS_COLUMN_CPU, Info::readablePercent(process.cpu));
    setCell(UI::PROCESS_COLUMN_MEMORY, Info::readableSize(process.memory));
}

void CProcessRow::setIndex(size_t index) {
    // every move is another layout
    if (m_index == index)
        return;

    const auto STRIPED = m_index.value_or(0) % 2 != index % 2;

    m_index = index;
    m_background->setAbsolutePosition({0.0, sc<double>(index) * UI::PROCESS_ROW_HEIGHT});

    if (STRIPED)
        m_background->refreshColors();
}

void CProcessRow::setCell(UI::eProcessColumn column, std::string&& text) {
    if (m_shown[column] == text)
        return;

    m_shown[column] = std::move(text);
    m_cells[column]->setText(m_shown[column]);
}
