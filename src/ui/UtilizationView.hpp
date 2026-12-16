#pragma once

#include "../helpers/Memory.hpp"

#include <string>

namespace Hyprtoolkit {
    class IElement;
}

class CHistory;
class CSampler;

// a part of the system on the utilization page: a button on the side with a preview of it, and its details
class IUtilizationView {
  public:
    virtual ~IUtilizationView() = default;

    virtual std::string title() const = 0;

    // whether there's anything to show, e.g. there might be no swap
    virtual bool available(const CSampler& sampler) const = 0;

    // under the title, e.g. "12.0% · 4.39 GHz"
    virtual std::string subtitle(const CSampler& sampler) const = 0;

    // for the preview, 0 - 1
    virtual const CHistory&           history(const CSampler& sampler) const = 0;

    virtual SP<Hyprtoolkit::IElement> element() const = 0;

    // from the latest sample, while it's shown
    virtual void update(const CSampler& sampler) = 0;
};
