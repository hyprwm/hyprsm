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

// of the text color, for the lines after the first
constexpr float SECONDARY_ALPHA = 0.6F;

// of the grid, e.g. a line at every 10 seconds of a minute
constexpr size_t      GRID_ROWS    = 4;
constexpr size_t      GRID_COLUMNS = 6;

std::vector<Vector2D> UI::graphPoints(const std::deque<double>& values, size_t length, double maximum) {
    std::vector<Vector2D> points;

    // it takes two for a line
    if (values.size() < 2 || length < values.size() || maximum <= 0)
        return points;

    points.reserve(values.size());

    // the ones that aren't there yet would be on the left
    const auto MISSING = length - values.size();

    for (size_t i = 0; i < values.size(); ++i) {
        points.emplace_back(sc<double>(MISSING + i) / sc<double>(length - 1), 1.0 - std::clamp(values[i] / maximum, 0.0, 1.0));
    }

    return points;
}

double UI::niceMaximum(double value, double base, double minimum) {
    value = std::max(value, minimum);

    // in the unit it's shown in, e.g. MiB, it's 1 - base
    double unit = 1;
    while (value / unit >= base) {
        unit *= base;
    }

    for (const double STEP : {1, 2, 5, 10, 20, 50, 100, 200, 500}) {
        if (value <= STEP * unit)
            return STEP * unit;
    }

    return base * unit;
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

CGraph::CGraph(SP<IBackend> backend, int thickness, bool grid, size_t lines) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                       ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                       ->commence();

    // under the lines
    for (size_t row = 1; grid && row < GRID_ROWS; ++row) {
        const auto Y = sc<double>(row) / GRID_ROWS;
        m_background->addChild(gridLine(WEAK, {{0.0, Y}, {1.0, Y}}));
    }

    for (size_t column = 1; grid && column < GRID_COLUMNS; ++column) {
        const auto X = sc<double>(column) / GRID_COLUMNS;
        m_background->addChild(gridLine(WEAK, {{X, 0.0}, {X, 1.0}}));
    }

    // the first over the rest
    for (size_t i = lines; i > 0; --i) {
        const auto FIRST = i == 1;
        const auto LINE  = CLineBuilder::begin()
                              ->color([WEAK, FIRST] -> CHyprColor {
                                  const auto& COLORS = WEAK->getPalette()->m_colors;
                                  return FIRST ? COLORS.accent : CHyprColor{sc<float>(COLORS.text.r), sc<float>(COLORS.text.g), sc<float>(COLORS.text.b), SECONDARY_ALPHA};
                              })
                              ->thick(thickness)
                              ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                              ->commence();
        LINE->setMargin(INSET);

        m_background->addChild(LINE);
        m_lines.insert(m_lines.begin(), LINE);
    }
}

SP<IElement> CGraph::element() const {
    return m_background;
}

void CGraph::setHistory(const CHistory& history) {
    setHistories({std::cref(history)}, 1);
}

void CGraph::setHistories(const std::vector<std::reference_wrapper<const CHistory>>& histories, double maximum) {
    for (size_t i = 0; i < m_lines.size() && i < histories.size(); ++i) {
        const auto& HISTORY = histories[i].get();
        m_lines[i]->rebuild()->points(UI::graphPoints(HISTORY.values(), HISTORY.length(), maximum))->commence();
    }
}
