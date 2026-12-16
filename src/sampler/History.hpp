#pragma once

#include <cstddef>
#include <deque>

// samples, a minute at the usual rate
constexpr size_t DEFAULT_HISTORY_LENGTH = 60;

// the latest values, oldest first
class CHistory {
  public:
    CHistory(size_t length);

    // drops the oldest one once it's full
    void push(double value);

    // only what was pushed, up to the length
    const std::deque<double>& values() const;
    size_t                    length() const;

  private:
    std::deque<double> m_values;
    size_t             m_length = 0;
};
