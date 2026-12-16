#include "BatteryView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
#include "Shorten.hpp"
#include "Stats.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>
#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;

// in characters, so it fits on the side
constexpr size_t MAX_TITLE_LENGTH = 24;

// what's not known, e.g. the power of a mouse's
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_CHARGE = 0,
    STAT_STATUS,
    STAT_POWER,
    STAT_TIME_LEFT,
    STAT_ENERGY,
    STAT_HEALTH,
    STAT_CYCLES,
};

static std::string status(Proc::eBatteryStatus status) {
    switch (status) {
        case Proc::BATTERY_CHARGING: return I18n::localize(I18n::TXT_KEY_BATTERY_CHARGING);
        case Proc::BATTERY_DISCHARGING: return I18n::localize(I18n::TXT_KEY_BATTERY_DISCHARGING);
        case Proc::BATTERY_NOT_CHARGING: return I18n::localize(I18n::TXT_KEY_BATTERY_NOT_CHARGING);
        case Proc::BATTERY_FULL: return I18n::localize(I18n::TXT_KEY_BATTERY_FULL);
        default: return I18n::localize(I18n::TXT_KEY_BATTERY_UNKNOWN);
    }
}

// e.g. "12.3 Wh"
static std::string wattHours(double value) {
    return std::format("{:.1f} Wh", value);
}

CBatteryView::CBatteryView(SP<IBackend> backend, const CSampler& sampler, std::string name) : m_backend(backend), m_name(std::move(name)) {
    const auto FOUND = battery(sampler);

    m_title =
        FOUND && !FOUND->get().battery.model.empty() ? UI::shorten(FOUND->get().battery.model, MAX_TITLE_LENGTH) : I18n::localize(I18n::TXT_KEY_BATTERY_TITLE, {{"name", m_name}});

    m_layout = UI::detailsLayout();
    m_graph  = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);

    const auto KIND = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    if (FOUND && FOUND->get().battery.peripheral)
        KIND->setText(I18n::localize(I18n::TXT_KEY_BATTERY_PERIPHERAL));

    const auto MAXIMUM = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    MAXIMUM->setText(Info::readablePercent(1));

    m_stats = makeUnique<CStats>(backend,
                                 std::vector<std::string>{
                                     I18n::localize(I18n::TXT_KEY_GRAPH_CHARGE),
                                     I18n::localize(I18n::TXT_KEY_STAT_STATUS),
                                     I18n::localize(I18n::TXT_KEY_STAT_POWER),
                                     I18n::localize(I18n::TXT_KEY_STAT_TIME_LEFT),
                                     I18n::localize(I18n::TXT_KEY_STAT_ENERGY),
                                     I18n::localize(I18n::TXT_KEY_STAT_HEALTH),
                                     I18n::localize(I18n::TXT_KEY_STAT_CYCLES),
                                 },
                                 STAT_COLUMNS);

    m_layout->addChild(UI::detailsHeader(m_backend, title(), KIND));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_CHARGE), MAXIMUM, sampler.historySeconds()));
    m_layout->addChild(m_stats->element());

    update(sampler);
}

CBatteryView::~CBatteryView() = default;

std::optional<std::reference_wrapper<const SBatterySample>> CBatteryView::battery(const CSampler& sampler) const {
    const auto& BATTERIES = sampler.batteries();
    const auto  IT        = std::ranges::find(BATTERIES, m_name, [](const auto& sample) { return sample.battery.name; });

    return IT == BATTERIES.end() ? std::nullopt : std::optional{std::cref(*IT)};
}

std::string CBatteryView::title() const {
    return m_title;
}

std::string CBatteryView::subtitle(const CSampler& sampler) const {
    const auto FOUND = battery(sampler);
    if (!FOUND)
        return "";

    const auto& BATTERY = FOUND->get().battery;
    return BATTERY.charge ? std::format("{} · {}", Info::readablePercent(*BATTERY.charge), status(BATTERY.status)) : status(BATTERY.status);
}

const CHistory& CBatteryView::history(const CSampler& sampler) const {
    const auto FOUND = battery(sampler);
    return FOUND ? FOUND->get().chargeHistory : m_noHistory;
}

double CBatteryView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CBatteryView::element() const {
    return m_layout;
}

void CBatteryView::update(const CSampler& sampler) {
    const auto FOUND = battery(sampler);
    if (!FOUND)
        return;

    const auto& BATTERY   = FOUND->get().battery;
    const auto  TIME_LEFT = Proc::batteryTimeLeft(BATTERY);

    m_graph->setHistory(FOUND->get().chargeHistory);

    m_stats->set(STAT_CHARGE, BATTERY.charge ? Info::readablePercent(*BATTERY.charge) : std::string{UNKNOWN});
    m_stats->set(STAT_STATUS, status(BATTERY.status));
    m_stats->set(STAT_POWER, BATTERY.power ? Info::readablePower(*BATTERY.power) : std::string{UNKNOWN});
    m_stats->set(STAT_TIME_LEFT, TIME_LEFT ? Info::readableDuration(*TIME_LEFT * 3600) : std::string{UNKNOWN});
    m_stats->set(STAT_ENERGY, BATTERY.energy && BATTERY.energyFull ? std::format("{} / {}", wattHours(*BATTERY.energy), wattHours(*BATTERY.energyFull)) : std::string{UNKNOWN});

    // how much it holds of what it did when it was new
    if (BATTERY.energyFull && BATTERY.energyDesign && *BATTERY.energyDesign > 0)
        m_stats->set(STAT_HEALTH, Info::readablePercent(*BATTERY.energyFull / *BATTERY.energyDesign));
    else
        m_stats->set(STAT_HEALTH, std::string{UNKNOWN});

    m_stats->set(STAT_CYCLES, BATTERY.cycles ? std::to_string(*BATTERY.cycles) : std::string{UNKNOWN});
}
