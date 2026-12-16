#include "History.hpp"

CHistory::CHistory(size_t length) : m_length(length) {
    ;
}

void CHistory::push(double value) {
    m_values.push_back(value);

    if (m_values.size() > m_length)
        m_values.pop_front();
}

const std::deque<double>& CHistory::values() const {
    return m_values;
}

size_t CHistory::length() const {
    return m_length;
}
