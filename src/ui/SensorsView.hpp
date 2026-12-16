#pragma once

#include "UtilizationView.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
}

namespace Proc {
    struct SHwmon;
}

class CGraph;
class CStats;

namespace UI {
    // what a hardware monitor reads, labeled
    struct SSensorGroup {
        std::string              title;
        std::vector<std::string> labels;
        std::vector<std::string> values;
    };

    // of the ones that read anything, by title. They're titled after the devices they're of, by real path, or after their drivers
    std::vector<SSensorGroup> sensorGroups(const std::vector<Proc::SHwmon>& hwmons, const std::unordered_map<std::string, std::string>& deviceNames);

    // at least 100 °C, so a cool system doesn't look hot
    double temperatureMaximum(const CHistory& history);
}

// every temperature, fan and power reading there is
class CSensorsView : public IUtilizationView {
  public:
    CSensorsView(SP<Hyprtoolkit::IBackend> backend, const CSampler& sampler);
    virtual ~CSensorsView();

    CSensorsView(const CSensorsView&) = delete;
    CSensorsView(CSensorsView&&)      = delete;

    virtual std::string               title() const;
    virtual std::string               subtitle(const CSampler& sampler) const;
    virtual const CHistory&           history(const CSampler& sampler) const;
    virtual double                    previewMaximum(const CSampler& sampler) const;
    virtual SP<Hyprtoolkit::IElement> element() const;
    virtual void                      update(const CSampler& sampler);

  private:
    // only when what they are changed, otherwise only their values are set
    void                                  setGroups(std::vector<UI::SSensorGroup> groups);

    WP<Hyprtoolkit::IBackend>             m_backend;
    SP<Hyprtoolkit::CColumnLayoutElement> m_layout;

    SP<Hyprtoolkit::CTextElement>         m_hottest;
    UP<CGraph>                            m_graph;
    SP<Hyprtoolkit::CTextElement>         m_maximum;

    SP<Hyprtoolkit::CColumnLayoutElement> m_groups;
    std::vector<UP<CStats>>               m_stats;

    // the titles and labels of what's shown
    std::vector<std::pair<std::string, std::vector<std::string>>> m_shown;
};
