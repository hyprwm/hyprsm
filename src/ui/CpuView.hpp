#pragma once

#include "UtilizationView.hpp"

#include <vector>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CProgressBarElement;
    class CTextElement;
    class IBackend;
}

class CGraph;
class CStats;

// how busy the cpu is, and each of its cores
class CCpuView : public IUtilizationView {
  public:
    CCpuView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler);
    virtual ~CCpuView();

    CCpuView(const CCpuView&) = delete;
    CCpuView(CCpuView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    struct SCore {
        SP<Hyprtoolkit::CProgressBarElement> bar;
        SP<Hyprtoolkit::CTextElement>        value;
    };

    // they're only known with a sample, and can go offline
    void                                  buildCores(size_t count);

    WP<Hyprtoolkit::IBackend>             m_backend;
    SP<Hyprtoolkit::CColumnLayoutElement> m_layout;

    UP<CGraph>                            m_graph;
    UP<CStats>                            m_stats;
    SP<Hyprtoolkit::CColumnLayoutElement> m_coreGrid;
    std::vector<SCore>                    m_cores;
};
