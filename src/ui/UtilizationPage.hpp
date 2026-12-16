#pragma once

#include "../helpers/Memory.hpp"

#include <string>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CProgressBarElement;
    class CScrollAreaElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

class CGraph;
class CSampler;

// how busy the cpu is, and how full the memory is
class CUtilizationPage {
  public:
    CUtilizationPage(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CUtilizationPage();

    CUtilizationPage(const CUtilizationPage&) = delete;
    CUtilizationPage(CUtilizationPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

  private:
    struct SCore {
        SP<Hyprtoolkit::CProgressBarElement> bar;
        SP<Hyprtoolkit::CTextElement>        value;
    };

    // a title, with value on the other side
    SP<Hyprtoolkit::IElement>     section(std::string&& title, SP<Hyprtoolkit::CTextElement> value) const;
    SP<Hyprtoolkit::CTextElement> text() const;

    // they're only known with a sample, and can go offline
    void buildCores(size_t count);

    // from the latest sample
    void                                  update();
    void                                  updateCpu();
    void                                  updateMemory();

    WP<Hyprtoolkit::IBackend>             m_backend;
    WP<CSampler>                          m_sampler;

    SP<Hyprtoolkit::CScrollAreaElement>   m_scroll;

    SP<Hyprtoolkit::CTextElement>         m_cpuValue;
    UP<CGraph>                            m_cpuGraph;
    SP<Hyprtoolkit::CColumnLayoutElement> m_coreGrid;
    std::vector<SCore>                    m_cores;

    SP<Hyprtoolkit::CTextElement>         m_memoryValue;
    UP<CGraph>                            m_memoryGraph;

    // only with swap
    SP<Hyprtoolkit::IElement>              m_swapSection;
    SP<Hyprtoolkit::CTextElement>          m_swapValue;
    SP<Hyprtoolkit::CProgressBarElement>   m_swapBar;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
