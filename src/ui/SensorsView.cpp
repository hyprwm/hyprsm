#include "SensorsView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
#include "Stats.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../proc/Sensors.hpp"
#include "../sampler/Sampler.hpp"

#include <algorithm>
#include <format>
#include <ranges>
#include <tuple>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Text.hpp>

using namespace Hyprtoolkit;

constexpr double GRAPH_HEIGHT    = 200;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;
constexpr size_t GROUPS_GAP      = 16;
constexpr size_t GROUP_GAP       = 6;

// in °C, of the graph at the least
constexpr double              MINIMUM_MAXIMUM = 100;

std::vector<UI::SSensorGroup> UI::sensorGroups(const std::vector<Proc::SHwmon>& hwmons, const std::unordered_map<std::string, std::string>& deviceNames) {
    std::vector<SSensorGroup> result;

    for (const auto& hwmon : hwmons) {
        const auto   DEVICE = deviceNames.find(hwmon.device);
        SSensorGroup group  = {.title = DEVICE == deviceNames.end() ? hwmon.name : DEVICE->second};

        // e.g. "Tctl", or by their place when they don't say
        for (const auto& [i, temperature] : hwmon.temperatures | std::views::enumerate) {
            group.labels.emplace_back(!temperature.label.empty() ? temperature.label : I18n::localize(I18n::TXT_KEY_SENSOR_TEMPERATURE, {{"index", std::to_string(i + 1)}}));
            group.values.emplace_back(Info::readableTemperature(temperature.celsius));
        }

        for (const auto& [i, fan] : hwmon.fans | std::views::enumerate) {
            group.labels.emplace_back(!fan.label.empty() ? fan.label : I18n::localize(I18n::TXT_KEY_SENSOR_FAN, {{"index", std::to_string(i + 1)}}));
            group.values.emplace_back(I18n::localize(I18n::TXT_KEY_RPM, {{"rpm", std::to_string(fan.rpm)}}));
        }

        if (const auto POWER = hwmon.power; POWER) {
            group.labels.emplace_back(I18n::localize(I18n::TXT_KEY_STAT_POWER));
            group.values.emplace_back(Info::readablePower(*POWER));
        }

        // e.g. a mouse's battery
        if (!group.labels.empty())
            result.emplace_back(std::move(group));
    }

    // the same between samples, whatever order they're read in
    std::ranges::stable_sort(result, [](const auto& a, const auto& b) { return std::tie(a.title, a.labels) < std::tie(b.title, b.labels); });
    return result;
}

double UI::temperatureMaximum(const CHistory& history) {
    const auto& VALUES = history.values();
    return VALUES.empty() ? MINIMUM_MAXIMUM : std::max(MINIMUM_MAXIMUM, std::ranges::max(VALUES));
}

// by the real paths of their devices, named like they are on the side
static std::unordered_map<std::string, std::string> deviceNames(const CSampler& sampler) {
    std::unordered_map<std::string, std::string> result;

    for (const auto& disk : sampler.disks()) {
        if (!disk.info.device.empty())
            result.emplace(disk.info.device, I18n::localize(I18n::TXT_KEY_DISK_TITLE, {{"name", disk.info.name}}));
    }

    for (const auto& gpu : sampler.gpus()) {
        if (!gpu.gpu.device.empty())
            result.emplace(gpu.gpu.device, I18n::localize(I18n::TXT_KEY_GPU_TITLE, {{"name", gpu.gpu.name}}));
    }

    return result;
}

CSensorsView::CSensorsView(SP<IBackend> backend, const CSampler& sampler) : m_backend(backend) {
    m_layout  = UI::detailsLayout();
    m_hottest = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_graph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_maximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    m_groups  = CColumnLayoutBuilder::begin()->gap(GROUPS_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_hottest));
    m_layout->addChild(UI::markedGraph(m_backend, m_graph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_HOTTEST), m_maximum, sampler.historySeconds()));
    m_layout->addChild(m_groups);
}

CSensorsView::~CSensorsView() = default;

std::string CSensorsView::title() const {
    return I18n::localize(I18n::TXT_KEY_UTILIZATION_SENSORS);
}

std::string CSensorsView::subtitle(const CSampler& sampler) const {
    const auto&             HWMONS  = sampler.latest().hwmons;
    const auto              HOTTEST = Proc::hottestTemperature(HWMONS);

    std::optional<uint64_t> fastest;
    for (const auto& hwmon : HWMONS) {
        for (const auto& fan : hwmon.fans) {
            fastest = std::max(fastest.value_or(0), fan.rpm);
        }
    }

    // e.g. "68 °C · 1200 RPM"
    std::vector<std::string> parts;
    if (HOTTEST)
        parts.emplace_back(Info::readableTemperature(*HOTTEST));

    if (fastest)
        parts.emplace_back(I18n::localize(I18n::TXT_KEY_RPM, {{"rpm", std::to_string(*fastest)}}));

    return parts | std::views::join_with(std::string_view{" · "}) | std::ranges::to<std::string>();
}

const CHistory& CSensorsView::history(const CSampler& sampler) const {
    return sampler.temperatureHistory();
}

double CSensorsView::previewMaximum(const CSampler& sampler) const {
    return UI::temperatureMaximum(sampler.temperatureHistory());
}

SP<IElement> CSensorsView::element() const {
    return m_layout;
}

void CSensorsView::update(const CSampler& sampler) {
    const auto& HISTORY = sampler.temperatureHistory();
    const auto  MAXIMUM = UI::temperatureMaximum(HISTORY);
    const auto  HOTTEST = Proc::hottestTemperature(sampler.latest().hwmons);

    m_hottest->setText(HOTTEST ? Info::readableTemperature(*HOTTEST) : std::string{});
    m_maximum->setText(Info::readableTemperature(MAXIMUM));
    m_graph->setHistories({std::cref(HISTORY)}, MAXIMUM);

    setGroups(UI::sensorGroups(sampler.latest().hwmons, deviceNames(sampler)));
}

void CSensorsView::setGroups(std::vector<UI::SSensorGroup> groups) {
    const auto SAME = std::ranges::equal(groups, m_shown, [](const auto& group, const auto& shown) { return group.title == shown.first && group.labels == shown.second; });

    if (!SAME) {
        m_groups->clearChildren();
        m_stats.clear();
        m_shown.clear();

        for (auto& group : groups) {
            const auto GROUP =
                CColumnLayoutBuilder::begin()->gap(GROUP_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

            const auto TITLE = UI::detailsText(m_backend, false, CFontSize::HT_FONT_H3);
            TITLE->setText(std::string{group.title});

            m_shown.emplace_back(group.title, group.labels);
            m_stats.emplace_back(makeUnique<CStats>(m_backend.lock(), std::move(group.labels), STAT_COLUMNS));

            GROUP->addChild(TITLE);
            GROUP->addChild(m_stats.back()->element());
            m_groups->addChild(GROUP);
        }
    }

    for (size_t i = 0; i < groups.size(); ++i) {
        for (size_t value = 0; value < groups[i].values.size(); ++value) {
            m_stats[i]->set(value, std::move(groups[i].values[value]));
        }
    }
}
