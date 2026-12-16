#pragma once

#include "UtilizationView.hpp"

#include <functional>
#include <optional>
#include <vector>

#include "../sampler/History.hpp"

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

struct SDiskSample;
class CGraph;
class CStats;

// how busy a disk is, and what's on it
class CDiskView : public IUtilizationView {
  public:
    // of the disk with that name, e.g. "nvme0n1"
    CDiskView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler, std::string name);
    virtual ~CDiskView();

    CDiskView(const CDiskView&) = delete;
    CDiskView(CDiskView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    // nothing when it's gone, the page drops it then
    std::optional<std::reference_wrapper<const SDiskSample>> disk(const CSampler& sampler) const;
    void                                                     updateVolumes(const SDiskSample& disk);

    WP<Hyprtoolkit::IBackend>                                m_backend;
    std::string                                              m_name;

    SP<Hyprtoolkit::CColumnLayoutElement>                    m_layout;
    SP<Hyprtoolkit::CTextElement>                            m_model;
    UP<CGraph>                                               m_activeGraph;
    UP<CGraph>                                               m_transferGraph;
    SP<Hyprtoolkit::CTextElement>                            m_transferMaximum;
    UP<CStats>                                               m_stats;

    SP<Hyprtoolkit::CColumnLayoutElement>                    m_volumes;
    std::vector<SP<Hyprtoolkit::CTextElement>>               m_volumeLines;
    std::vector<std::string>                                 m_shownVolumes;

    // for when it's gone, until the page drops it
    CHistory m_noHistory = CHistory{0};
};
