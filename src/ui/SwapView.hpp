#pragma once

#include "UtilizationView.hpp"

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

class CGraph;

// how full the swap is
class CSwapView : public IUtilizationView {
  public:
    CSwapView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler);
    virtual ~CSwapView();

    CSwapView(const CSwapView&) = delete;
    CSwapView(CSwapView&&)      = delete;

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
    SP<Hyprtoolkit::CTextElement>         m_used;

    // how much is compressed into memory before it's swapped, or swapped into it. Hidden when they're not used
    SP<Hyprtoolkit::CTextElement> m_zswap;
    SP<Hyprtoolkit::CTextElement> m_zram;
};
