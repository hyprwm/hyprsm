#pragma once

#include "UtilizationView.hpp"

#include <cstdint>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

namespace Proc {
    struct SMemInfo;
}

class CCompositionBar;
class CGraph;
class CStats;

namespace UI {
    // what all of the memory is used for, adding up to the total
    struct SMemoryComposition {
        uint64_t inUse    = 0;
        uint64_t modified = 0;
        uint64_t cached   = 0;
        uint64_t free     = 0;
    };

    SMemoryComposition memoryComposition(const Proc::SMemInfo& memory);
}

// how full the memory is, and with what
class CMemoryView : public IUtilizationView {
  public:
    CMemoryView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler);
    virtual ~CMemoryView();

    CMemoryView(const CMemoryView&) = delete;
    CMemoryView(CMemoryView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    WP<Hyprtoolkit::IBackend>             m_backend;
    SP<Hyprtoolkit::CColumnLayoutElement> m_layout;

    SP<Hyprtoolkit::CTextElement>         m_total;
    UP<CGraph>                            m_graph;
    SP<Hyprtoolkit::CTextElement>         m_maximum;
    UP<CCompositionBar>                   m_composition;
    UP<CStats>                            m_stats;
};
