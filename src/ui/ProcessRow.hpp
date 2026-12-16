#pragma once

#include "ProcessColumns.hpp"

#include "../helpers/Memory.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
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
    // onMenu gets the pid and the name, on a right click
    CProcessRow(SP<Hyprtoolkit::IBackend> backend, std::function<void(int32_t, const std::string&)> onMenu);
    ~CProcessRow() = default;

    CProcessRow(const CProcessRow&) = delete;
    CProcessRow(CProcessRow&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // only what changed is set again
    void update(const Proc::SProcessUsage& process, const std::string& user);

    // where it is in the list it's absolutely positioned in
    void setIndex(size_t index);

  private:
    void                                                                setCell(UI::eProcessColumn column, std::string&& text);

    SP<Hyprtoolkit::CRectangleElement>                                  m_background;
    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_cells;

    // what's shown, every new one is a new texture
    std::array<std::string, UI::PROCESS_COLUMN_COUNT> m_shown;

    std::optional<size_t>                             m_index;
    int32_t                                           m_pid     = 0;
    bool                                              m_hovered = false;
};
