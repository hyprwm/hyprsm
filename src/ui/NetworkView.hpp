#pragma once

#include "UtilizationView.hpp"

#include "../sampler/History.hpp"

#include <array>
#include <functional>
#include <optional>
#include <string>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

struct SInterfaceSample;
class CGraph;
class CStats;

namespace UI {
    // in bytes a second, a round one in bits that fits both
    double networkMaximum(const SInterfaceSample& interface);
}

// what goes through a network interface
class CNetworkView : public IUtilizationView {
  public:
    // of the interface with that name, e.g. "enp10s0"
    CNetworkView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler, std::string name);
    virtual ~CNetworkView();

    CNetworkView(const CNetworkView&) = delete;
    CNetworkView(CNetworkView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    // nothing when it's gone, the page drops it then
    std::optional<std::reference_wrapper<const SInterfaceSample>> interface(const CSampler& sampler) const;
    void                                                          setLine(size_t index, std::string&& text);

    WP<Hyprtoolkit::IBackend>                                     m_backend;
    std::string                                                   m_name;

    // what kind it is, it doesn't change
    std::string                                  m_title;

    SP<Hyprtoolkit::CColumnLayoutElement>        m_layout;
    UP<CGraph>                                   m_graph;
    SP<Hyprtoolkit::CTextElement>                m_maximum;
    UP<CStats>                                   m_stats;

    std::array<SP<Hyprtoolkit::CTextElement>, 2> m_lines;
    std::array<std::string, 2>                   m_shownLines;

    // for when it's gone, until the page drops it
    CHistory m_noHistory = CHistory{0};
};
