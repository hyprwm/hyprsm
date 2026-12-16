#pragma once

#include "../helpers/Memory.hpp"

#include <functional>
#include <string>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CRowLayoutElement;
    class IBackend;
    class IElement;
}

class CDeviceButton;
class CSampler;
class IUtilizationView;

// the parts of the system on the side, with the details of the picked one next to them. Disks and the like come and go
class CUtilizationPage {
  public:
    CUtilizationPage(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CUtilizationPage();

    CUtilizationPage(const CUtilizationPage&) = delete;
    CUtilizationPage(CUtilizationPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    // e.g. bridges and VPNs, they're hidden at first
    void setShowVirtualInterfaces(bool show);

    // every part again, e.g. their graphs span another time
    void rebuild();

  private:
    struct SPart {
        // the same between samples, e.g. "disk:nvme0n1"
        std::string          key;
        UP<IUtilizationView> view;
        UP<CDeviceButton>    button;
    };

    // a part there should be, and how to make it
    struct SWantedPart {
        std::string                           key;
        std::function<UP<IUtilizationView>()> make;
    };

    // in the order they're shown
    std::vector<SWantedPart> wantedParts() const;

    // with what there should be now, only when it changed
    void syncParts();
    void select(const std::string& key);

    // from the latest sample
    void                                   update();

    WP<Hyprtoolkit::IBackend>              m_backend;
    WP<CSampler>                           m_sampler;

    SP<Hyprtoolkit::CRowLayoutElement>     m_layout;
    SP<Hyprtoolkit::CColumnLayoutElement>  m_sidebar;
    SP<Hyprtoolkit::CColumnLayoutElement>  m_details;

    std::vector<SPart>                     m_parts;
    std::string                            m_selected;
    bool                                   m_showVirtualInterfaces = false;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
