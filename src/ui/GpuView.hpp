#pragma once

#include "UtilizationView.hpp"

#include "../sampler/History.hpp"

#include <functional>
#include <optional>
#include <string>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

struct SGpuSample;
class CGraph;
class CStats;

// how busy a gpu is, and how full its memory is
class CGpuView : public IUtilizationView {
  public:
    // of the gpu with that name, e.g. "card1"
    CGpuView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler, std::string name);
    virtual ~CGpuView();

    CGpuView(const CGpuView&) = delete;
    CGpuView(CGpuView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    // nothing when it's gone, the page drops it then
    std::optional<std::reference_wrapper<const SGpuSample>> gpu(const CSampler& sampler) const;

    WP<Hyprtoolkit::IBackend>                               m_backend;
    std::string                                             m_name;

    SP<Hyprtoolkit::CColumnLayoutElement>                   m_layout;
    SP<Hyprtoolkit::CTextElement>                           m_vendor;
    UP<CGraph>                                              m_busyGraph;
    UP<CGraph>                                              m_vramGraph;
    SP<Hyprtoolkit::CTextElement>                           m_vramMaximum;
    UP<CStats>                                              m_stats;

    // for when it's gone, until the page drops it
    CHistory m_noHistory = CHistory{0};
};
