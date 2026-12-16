#pragma once

#include "../helpers/Memory.hpp"

#include <deque>
#include <functional>
#include <vector>

#include <hyprutils/math/Vector2D.hpp>

namespace Hyprtoolkit {
    class CLineElement;
    class CRectangleElement;
    class IBackend;
    class IElement;
}

class CHistory;

namespace UI {
    // for a line with the newest on the right, as if there were length of them. 0 is at the bottom, maximum at the top
    std::vector<Hyprutils::Math::Vector2D> graphPoints(const std::deque<double>& values, size_t length, double maximum = 1);

    // a round one that fits value: 1, 2 or 5 of a power of base, e.g. 1024 for bytes, so it reads nicely. At least minimum
    double niceMaximum(double value, double base, double minimum);
}

// lines of values over time, in a box
class CGraph {
  public:
    // thickness of the lines, in logical pixels. A grid is for the big ones, it's every quarter, and every sixth of the time
    CGraph(SP<Hyprtoolkit::IBackend> backend, int thickness = 2, bool grid = false, size_t lines = 1);
    ~CGraph() = default;

    CGraph(const CGraph&) = delete;
    CGraph(CGraph&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // of 0 - 1 values, the first line
    void setHistory(const CHistory& history);

    // one for each line, scaled so maximum is at the top
    void setHistories(const std::vector<std::reference_wrapper<const CHistory>>& histories, double maximum);

  private:
    SP<Hyprtoolkit::CRectangleElement> m_background;

    // the first is the accent's, the rest are fainter
    std::vector<SP<Hyprtoolkit::CLineElement>> m_lines;
};
