#pragma once

#include "ProcessSort.hpp"

#include "../helpers/Memory.hpp"
#include "../proc/Users.hpp"

#include <array>
#include <cstdint>
#include <unordered_map>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

class CProcessRow;
class CSampler;

// every process, the busiest first unless it's sorted otherwise
class CProcessesPage {
  public:
    CProcessesPage(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CProcessesPage();

    CProcessesPage(const CProcessesPage&) = delete;
    CProcessesPage(CProcessesPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

  private:
    SP<Hyprtoolkit::IElement> header();
    void                      sortBy(UI::eProcessColumn column);

    // with an arrow on the sorted one
    void updateHeader();

    // from the latest sample
    void                                                                update();

    WP<Hyprtoolkit::IBackend>                                           m_backend;
    WP<CSampler>                                                        m_sampler;

    SP<Hyprtoolkit::CColumnLayoutElement>                               m_layout;
    SP<Hyprtoolkit::CColumnLayoutElement>                               m_list;

    std::array<SP<Hyprtoolkit::CTextElement>, UI::PROCESS_COLUMN_COUNT> m_headers;
    UI::SProcessSort                                                    m_sort;

    std::unordered_map<int32_t, UP<CProcessRow>>                        m_rows;

    // of the rows in the list, by pid
    std::vector<int32_t>                   m_order;

    CUsers                                 m_users;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
