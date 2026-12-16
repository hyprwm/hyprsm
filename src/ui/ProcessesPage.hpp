#pragma once

#include "../helpers/Memory.hpp"
#include "../proc/Users.hpp"

#include <cstdint>
#include <unordered_map>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class IBackend;
    class IElement;
}

class CProcessRow;
class CSampler;

// every process, the busiest first
class CProcessesPage {
  public:
    CProcessesPage(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CProcessesPage();

    CProcessesPage(const CProcessesPage&) = delete;
    CProcessesPage(CProcessesPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

  private:
    SP<Hyprtoolkit::IElement> header() const;

    // from the latest sample
    void                                         update();

    WP<Hyprtoolkit::IBackend>                    m_backend;
    WP<CSampler>                                 m_sampler;

    SP<Hyprtoolkit::CColumnLayoutElement>        m_layout;
    SP<Hyprtoolkit::CColumnLayoutElement>        m_list;

    std::unordered_map<int32_t, UP<CProcessRow>> m_rows;

    // of the rows in the list, by pid
    std::vector<int32_t>                   m_order;

    CUsers                                 m_users;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
