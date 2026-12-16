#pragma once

#include "../helpers/Memory.hpp"

#include <deque>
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
    // from 0 - 1 values, for a line with the newest on the right, as if there were length of them. 0 is at the bottom
    std::vector<Hyprutils::Math::Vector2D> graphPoints(const std::deque<double>& values, size_t length);
}

// a line of values over time, in a box
class CGraph {
  public:
    // thickness of the line, in logical pixels. A grid is for the big ones, it's every quarter, and every sixth of the time
    CGraph(SP<Hyprtoolkit::IBackend> backend, int thickness = 2, bool grid = false);
    ~CGraph() = default;

    CGraph(const CGraph&) = delete;
    CGraph(CGraph&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // of 0 - 1 values
    void setHistory(const CHistory& history);

  private:
    SP<Hyprtoolkit::CRectangleElement> m_background;
    SP<Hyprtoolkit::CLineElement>      m_line;
};
