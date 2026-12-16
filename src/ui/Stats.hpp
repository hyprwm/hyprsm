#pragma once

#include "../helpers/Memory.hpp"

#include <string>
#include <vector>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

// labels with their values under them, in a grid
class CStats {
  public:
    CStats(SP<Hyprtoolkit::IBackend> backend, std::vector<std::string> labels, size_t columns);
    ~CStats() = default;

    CStats(const CStats&) = delete;
    CStats(CStats&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // of the label at index, only set again when it changed
    void set(size_t index, std::string&& value);

  private:
    SP<Hyprtoolkit::CColumnLayoutElement>      m_layout;
    std::vector<SP<Hyprtoolkit::CTextElement>> m_values;
    std::vector<std::string>                   m_shown;
};
