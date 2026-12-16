#pragma once

#include "../helpers/Memory.hpp"

#include <string>

#include <hyprtoolkit/types/FontTypes.hpp>

namespace Hyprtoolkit {
    class CColumnLayoutElement;
    class CTextElement;
    class IBackend;
    class IElement;
}

class CGraph;

// pieces the details on the utilization page are made of
namespace UI {
    // dim ones are for what's less important, e.g. labels
    SP<Hyprtoolkit::CTextElement> detailsText(const WP<Hyprtoolkit::IBackend>& backend, bool dim = false,
                                              Hyprtoolkit::CFontSize::eSizingBase size = Hyprtoolkit::CFontSize::HT_FONT_TEXT);

    // a big title, with something on the other side of it
    SP<Hyprtoolkit::IElement> detailsHeader(const WP<Hyprtoolkit::IBackend>& backend, std::string&& title, SP<Hyprtoolkit::IElement> other);

    // a graph is as big as what it's in
    SP<Hyprtoolkit::IElement> graphBox(const UP<CGraph>& graph, double height);

    // the details, one under the other
    SP<Hyprtoolkit::CColumnLayoutElement> detailsLayout();
}
