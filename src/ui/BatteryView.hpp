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

struct SBatterySample;
class CGraph;
class CStats;

// how charged a battery is, the system's or a peripheral's
class CBatteryView : public IUtilizationView {
  public:
    // of the battery with that name, e.g. "BAT0"
    CBatteryView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler, std::string name);
    virtual ~CBatteryView();

    CBatteryView(const CBatteryView&) = delete;
    CBatteryView(CBatteryView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    // nothing when it's gone, the page drops it then
    std::optional<std::reference_wrapper<const SBatterySample>> battery(const CSampler& sampler) const;

    WP<Hyprtoolkit::IBackend>                                   m_backend;
    std::string                                                 m_name;

    // of its model, it doesn't change
    std::string                           m_title;

    SP<Hyprtoolkit::CColumnLayoutElement> m_layout;
    UP<CGraph>                            m_graph;
    UP<CStats>                            m_stats;

    // for when it's gone, until the page drops it
    CHistory m_noHistory = CHistory{0};
};
