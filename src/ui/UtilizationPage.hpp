#pragma once

#include "../helpers/Memory.hpp"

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

// the parts of the system on the side, with the details of the picked one next to them
class CUtilizationPage {
  public:
    CUtilizationPage(SP<Hyprtoolkit::IBackend> backend, WP<CSampler> sampler);
    ~CUtilizationPage();

    CUtilizationPage(const CUtilizationPage&) = delete;
    CUtilizationPage(CUtilizationPage&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

  private:
    struct SPart {
        UP<IUtilizationView> view;
        UP<CDeviceButton>    button;
    };

    void add(SP<Hyprtoolkit::IBackend> backend, UP<IUtilizationView>&& view);
    void select(size_t index);

    // from the latest sample
    void                                   update();

    WP<CSampler>                           m_sampler;

    SP<Hyprtoolkit::CRowLayoutElement>     m_layout;
    SP<Hyprtoolkit::IElement>              m_sidebar;
    SP<Hyprtoolkit::CColumnLayoutElement>  m_details;

    std::vector<SPart>                     m_parts;
    size_t                                 m_selected = 0;

    Hyprutils::Signal::CHyprSignalListener m_sampledListener;
};
