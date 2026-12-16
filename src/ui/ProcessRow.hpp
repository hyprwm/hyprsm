#pragma once

#include "ProcessColumns.hpp"

#include "../helpers/Memory.hpp"

#include <array>
#include <string>

namespace Hyprtoolkit {
    class CRectangleElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

namespace Proc {
    struct SProcessUsage;
}

// a process in the list
class CProcessRow {
  public:
    CProcessRow(SP<Hyprtoolkit::IBackend> backend);
    ~CProcessRow() = default;

    CProcessRow(const CProcessRow&) = delete;
    CProcessRow(CProcessRow&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // only what changed is set again
    void update(const Proc::SProcessUsage& process, const std::string& user);

  private:
    void                                                                setCell(UI::eProcessColumn column, std::string&& text);

    SP<Hyprtoolkit::CRectangleElement>                                  m_background;
    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_cells;

    // what's shown, every new one is a new texture
    std::array<std::string, UI::PROCESS_COLUMN_COUNT> m_shown;

    bool                                              m_hovered = false;
};
