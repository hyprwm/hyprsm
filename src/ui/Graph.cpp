#include "Graph.hpp"

#include "../sampler/History.hpp"

#include <algorithm>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Line.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// so the line isn't cut in half at the edges
constexpr float INSET = 4;

// of the grid, e.g. a line at every 10 seconds of a minute
constexpr size_t      GRID_ROWS    = 4;
constexpr size_t      GRID_COLUMNS = 6;

std::vector<Vector2D> UI::graphPoints(const std::deque<double>& values, size_t length) {
    std::vector<Vector2D> points;

    // it takes two for a line
    if (values.size() < 2 || length < values.size())
        return points;

    points.reserve(values.size());

    // the ones that aren't there yet would be on the left
    const auto MISSING = length - values.size();

    for (size_t i = 0; i < values.size(); ++i) {
        points.emplace_back(sc<double>(MISSING + i) / sc<double>(length - 1), 1.0 - std::clamp(values[i], 0.0, 1.0));
    }

    return points;
}

// from [0, 0] to [1, 1], in a box with the line's inset
static SP<CLineElement> gridLine(const WP<IBackend>& backend, std::vector<Vector2D>&& points) {
    const auto LINE = CLineBuilder::begin()
                          ->color([backend] { return backend->getPalette()->m_colors.alternateBase; })
                          ->thick(1)
                          ->points(std::move(points))
                          ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                          ->commence();

    LINE->setMargin(INSET);
    return LINE;
}

CGraph::CGraph(SP<IBackend> backend, int thickness, bool grid) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                       ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                       ->commence();

    m_line = CLineBuilder::begin()
                 ->color([WEAK] { return WEAK->getPalette()->m_colors.accent; })
                 ->thick(thickness)
                 ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                 ->commence();
    m_line->setMargin(INSET);

    // under the line
    for (size_t row = 1; grid && row < GRID_ROWS; ++row) {
        const auto Y = sc<double>(row) / GRID_ROWS;
        m_background->addChild(gridLine(WEAK, {{0.0, Y}, {1.0, Y}}));
    }

    for (size_t column = 1; grid && column < GRID_COLUMNS; ++column) {
        const auto X = sc<double>(column) / GRID_COLUMNS;
        m_background->addChild(gridLine(WEAK, {{X, 0.0}, {X, 1.0}}));
    }

    m_background->addChild(m_line);
}

SP<IElement> CGraph::element() const {
    return m_background;
}

void CGraph::setHistory(const CHistory& history) {
    m_line->rebuild()->points(UI::graphPoints(history.values(), history.length()))->commence();
}
