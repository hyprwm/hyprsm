#pragma once

#include "ProcessColumns.hpp"

#include "../helpers/Memory.hpp"

#include <array>
#include <cstddef>
#include <functional>
#include <optional>
#include <string>

#include <hyprtoolkit/palette/Color.hpp>

namespace Hyprtoolkit {
    class CImageElement;
    class CNullElement;
    class CRectangleElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

namespace Proc {
    struct SProcessUsage;
}

namespace UI {
    struct SHeatScale;
}

struct SAppIcon;

// a process in the list, or a group of them
class CProcessRow {
  public:
    // on a left click, and on a right one. With icons, there's room for one even when there's none
    CProcessRow(SP<Hyprtoolkit::IBackend> backend, bool withIcon, std::function<void()> onClick, std::function<void()> onMenu);
    ~CProcessRow() = default;

    CProcessRow(const CProcessRow&) = delete;
    CProcessRow(CProcessRow&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // only what changed is set again. One in a group is indented under it. How much it takes is compared to the scale, how long it's been running to the uptime
    void showProcess(const Proc::SProcessUsage& process, const std::string& user, bool inGroup, const UI::SHeatScale& scale, std::optional<double> uptime);
    void showGroup(const Proc::SProcessUsage& summary, const std::string& user, size_t count, bool expanded, const UI::SHeatScale& scale, std::optional<double> uptime);

    // the rest are hidden
    void setColumns(const UI::CProcessColumns& columns);

    // nothing for none
    void setIcon(SP<SAppIcon> icon);

    // where it is in the list it's absolutely positioned in, every other one is striped
    void setPlace(double y, bool striped);

    // picked, e.g. from the keyboard
    void setSelected(bool selected);

  private:
    void show(const Proc::SProcessUsage& process, const std::string& user, const UI::SHeatScale& scale, std::optional<double> uptime);

    // behind the shown columns that have heat
    void                                                                placeHeat();
    void                                                                setText(const SP<Hyprtoolkit::CTextElement>& element, std::string& shown, std::string&& text);
    void                                                                setCell(UI::eProcessColumn column, std::string&& text);
    void                                                                setHeat(UI::eProcessColumn column, std::optional<Hyprtoolkit::CHyprColor> color);

    SP<Hyprtoolkit::CRectangleElement>                                  m_background;
    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_cells;

    // what each of them is in, which is hidden with the column
    std::array<SP<Hyprtoolkit::IElement>, UI::PROCESS_COLUMN_COUNT> m_columnCells;
    UI::CProcessColumns                                             m_columns = UI::defaultProcessColumns();

    // behind the columns that have heat, by column
    std::array<SP<Hyprtoolkit::CRectangleElement>, UI::PROCESS_COLUMN_COUNT>     m_heat;
    std::array<std::optional<Hyprtoolkit::CHyprColor>, UI::PROCESS_COLUMN_COUNT> m_heatColors;

    // in front of the name: the arrow of a group, and the space a process in one is indented by
    SP<Hyprtoolkit::CTextElement> m_lead;
    SP<Hyprtoolkit::CNullElement> m_indent;

    // only with icons
    SP<Hyprtoolkit::CNullElement> m_iconSlot;
    SP<SAppIcon>                  m_icon;

    // what's shown, every new one is a new texture
    std::array<std::string, UI::PROCESS_COLUMN_COUNT> m_shown;
    std::string                                       m_shownLead;

    std::optional<double>                             m_y;
    bool                                              m_striped  = false;
    bool                                              m_hovered  = false;
    bool                                              m_selected = false;
};
