#include "NetworkView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
#include "Stats.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>
#include <format>
#include <ranges>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;
constexpr size_t LINE_GAP        = 4;

// the graph doesn't go lower, an idle network would show noise as a lot. In bytes, it's 100 kbps
constexpr double MINIMUM_THROUGHPUT = 100'000.0 / 8;
constexpr double BIT_BASE           = 1000;

// what's not known, e.g. the speed of wireless
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_SEND = 0,
    STAT_RECEIVE,
    STAT_SENT,
    STAT_RECEIVED,
    STAT_LINK_SPEED,
    STAT_MAC,

    // only of wireless ones
    STAT_SIGNAL,
};

//NOLINTNEXTLINE
enum eLine : uint8_t {
    LINE_IPV4 = 0,
    LINE_IPV6,
};

static double largest(const CHistory& history) {
    return history.values().empty() ? 0 : std::ranges::max(history.values());
}

double UI::networkMaximum(const SInterfaceSample& interface) {
    const auto LARGEST = std::max(largest(interface.receiveHistory), largest(interface.sendHistory));

    // round in bits, that's how it's shown
    return UI::niceMaximum(LARGEST * 8, BIT_BASE, MINIMUM_THROUGHPUT * 8) / 8;
}

static std::string joined(const std::vector<std::string>& texts) {
    if (texts.empty())
        return std::string{UNKNOWN};

    return texts | std::views::join_with(std::string_view{", "}) | std::ranges::to<std::string>();
}

CNetworkView::CNetworkView(SP<IBackend> backend, const CSampler& sampler, std::string name) : m_backend(backend), m_name(std::move(name)) {
    const auto FOUND = interface(sampler);

    // e.g. "Ethernet enp10s0", the virtual ones are just their names
    if (FOUND && FOUND->get().info.wireless)
        m_title = I18n::localize(I18n::TXT_KEY_NET_WIFI, {{"name", m_name}});
    else if (FOUND && FOUND->get().info.physical)
        m_title = I18n::localize(I18n::TXT_KEY_NET_ETHERNET, {{"name", m_name}});
    else
        m_title = m_name;

    m_layout  = UI::detailsLayout();
    m_graph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true, 2);
    m_maximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);

    std::vector<std::string> labels = {
        I18n::localize(I18n::TXT_KEY_NET_SEND),     I18n::localize(I18n::TXT_KEY_NET_RECEIVE),    I18n::localize(I18n::TXT_KEY_NET_SENT),
        I18n::localize(I18n::TXT_KEY_NET_RECEIVED), I18n::localize(I18n::TXT_KEY_NET_LINK_SPEED), I18n::localize(I18n::TXT_KEY_NET_MAC),
    };

    if (FOUND && FOUND->get().info.wireless)
        labels.emplace_back(I18n::localize(I18n::TXT_KEY_NET_SIGNAL));

    m_stats = makeUnique<CStats>(backend, std::move(labels), STAT_COLUMNS);

    const auto LINES =
        CColumnLayoutBuilder::begin()->gap(LINE_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    for (auto& line : m_lines) {
        line = UI::detailsText(m_backend, true);
        LINES->addChild(line);
    }

    // nothing on the other side
    const auto NOTHING = UI::detailsText(m_backend);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), NOTHING));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_THROUGHPUT), m_maximum, sampler.historySeconds()));
    m_layout->addChild(m_stats->element());
    m_layout->addChild(LINES);

    update(sampler);
}

CNetworkView::~CNetworkView() = default;

std::optional<std::reference_wrapper<const SInterfaceSample>> CNetworkView::interface(const CSampler& sampler) const {
    const auto& INTERFACES = sampler.interfaces();
    const auto  IT         = std::ranges::find(INTERFACES, m_name, [](const auto& interface) { return interface.info.name; });

    return IT == INTERFACES.end() ? std::nullopt : std::optional{std::cref(*IT)};
}

std::string CNetworkView::title() const {
    return m_title;
}

std::string CNetworkView::subtitle(const CSampler& sampler) const {
    const auto FOUND = interface(sampler);
    if (!FOUND)
        return "";

    const auto& INTERFACE = FOUND->get();
    if (!INTERFACE.info.up)
        return I18n::localize(I18n::TXT_KEY_NET_DISCONNECTED);

    return std::format("↑ {} · ↓ {}", Info::readableBitRate(INTERFACE.sendRate), Info::readableBitRate(INTERFACE.receiveRate));
}

const CHistory& CNetworkView::history(const CSampler& sampler) const {
    const auto FOUND = interface(sampler);
    return FOUND ? FOUND->get().receiveHistory : m_noHistory;
}

double CNetworkView::previewMaximum(const CSampler& sampler) const {
    const auto FOUND = interface(sampler);
    return FOUND ? UI::networkMaximum(FOUND->get()) : 1;
}

SP<IElement> CNetworkView::element() const {
    return m_layout;
}

void CNetworkView::update(const CSampler& sampler) {
    const auto FOUND = interface(sampler);
    if (!FOUND)
        return;

    const auto& INTERFACE = FOUND->get();
    const auto& INFO      = INTERFACE.info;
    const auto  MAXIMUM   = UI::networkMaximum(INTERFACE);

    m_graph->setHistories({std::cref(INTERFACE.receiveHistory), std::cref(INTERFACE.sendHistory)}, MAXIMUM);
    m_maximum->setText(Info::readableBitRate(MAXIMUM));

    m_stats->set(STAT_SEND, Info::readableBitRate(INTERFACE.sendRate));
    m_stats->set(STAT_RECEIVE, Info::readableBitRate(INTERFACE.receiveRate));
    m_stats->set(STAT_SENT, Info::readableSize(INTERFACE.totalSent));
    m_stats->set(STAT_RECEIVED, Info::readableSize(INTERFACE.totalReceived));

    // it's in Mb/s, the rest is in bytes
    m_stats->set(STAT_LINK_SPEED, INFO.speed ? Info::readableBitRate(sc<double>(*INFO.speed) * 1'000'000 / 8) : std::string{UNKNOWN});
    m_stats->set(STAT_MAC, INFO.mac.empty() ? std::string{UNKNOWN} : std::string{INFO.mac});

    // e.g. "77% (-56 dBm)". Wired ones have no such stat, it's not set
    m_stats->set(STAT_SIGNAL, INFO.signal ? std::format("{} ({} dBm)", Info::readablePercent(INFO.signal->quality), INFO.signal->level) : std::string{UNKNOWN});

    setLine(LINE_IPV4, I18n::localize(I18n::TXT_KEY_NET_IPV4, {{"addresses", joined(INFO.ipv4)}}));
    setLine(LINE_IPV6, I18n::localize(I18n::TXT_KEY_NET_IPV6, {{"addresses", joined(INFO.ipv6)}}));
}

void CNetworkView::setLine(size_t index, std::string&& text) {
    if (m_shownLines[index] == text)
        return;

    m_shownLines[index] = std::move(text);
    m_lines[index]->setText(m_shownLines[index]);
}
