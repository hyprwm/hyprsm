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

    // like on a chart: what it's of and its maximum over it, and the time it spans under it
    SP<Hyprtoolkit::IElement> markedGraph(const WP<Hyprtoolkit::IBackend>& backend, const UP<CGraph>& graph, double height, std::string&& title, SP<Hyprtoolkit::IElement> maximum,
                                          size_t seconds);

    // the details, one under the other
    SP<Hyprtoolkit::CColumnLayoutElement> detailsLayout();
}
