#include "DiskView.hpp"
#include "Details.hpp"
#include "Graph.hpp"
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

constexpr double GRAPH_HEIGHT    = 140;
constexpr int    GRAPH_THICKNESS = 2;
constexpr size_t STAT_COLUMNS    = 4;
constexpr size_t LINE_GAP        = 4;

// the transfer graph doesn't go lower, idle disks would show noise as a lot
constexpr double MINIMUM_TRANSFER = 1024.0 * 1024;
constexpr double BYTE_BASE        = 1024;

// what's not known, e.g. how long it takes when it did nothing
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_ACTIVE_TIME = 0,
    STAT_RESPONSE_TIME,
    STAT_READ_SPEED,
    STAT_WRITE_SPEED,
    STAT_CAPACITY,
    STAT_TYPE,
    STAT_TEMPERATURE,
    STAT_IO_STALLED,
};

static std::string diskType(const Proc::SDiskInfo& info) {
    return I18n::localize(info.rotational ? I18n::TXT_KEY_DISK_HDD : I18n::TXT_KEY_DISK_SSD);
}

static double largest(const CHistory& history) {
    return history.values().empty() ? 0 : std::ranges::max(history.values());
}

CDiskView::CDiskView(SP<IBackend> backend, const CSampler& sampler, std::string name) : m_backend(backend), m_name(std::move(name)) {
    m_layout          = UI::detailsLayout();
    m_model           = UI::detailsText(m_backend, true, CFontSize::HT_FONT_H3);
    m_activeGraph     = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true);
    m_transferGraph   = makeUnique<CGraph>(backend, GRAPH_THICKNESS, true, 2);
    m_transferMaximum = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    m_volumes = CColumnLayoutBuilder::begin()->gap(LINE_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    const auto ACTIVE_MAXIMUM = UI::detailsText(m_backend, true, CFontSize::HT_FONT_SMALL);
    ACTIVE_MAXIMUM->setText(Info::readablePercent(1));

    m_stats = makeUnique<CStats>(backend,
                                 std::vector<std::string>{
                                     I18n::localize(I18n::TXT_KEY_GRAPH_ACTIVE_TIME),
                                     I18n::localize(I18n::TXT_KEY_STAT_RESPONSE_TIME),
                                     I18n::localize(I18n::TXT_KEY_STAT_READ_SPEED),
                                     I18n::localize(I18n::TXT_KEY_STAT_WRITE_SPEED),
                                     I18n::localize(I18n::TXT_KEY_STAT_CAPACITY),
                                     I18n::localize(I18n::TXT_KEY_STAT_TYPE),
                                     I18n::localize(I18n::TXT_KEY_STAT_TEMPERATURE),
                                     I18n::localize(I18n::TXT_KEY_STAT_IO_STALLED),
                                 },
                                 STAT_COLUMNS);

    const auto SECONDS = sampler.historySeconds();

    m_layout->addChild(UI::detailsHeader(m_backend, title(), m_model));
    m_layout->addChild(UI::markedGraph(m_backend, m_activeGraph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_ACTIVE_TIME), ACTIVE_MAXIMUM, SECONDS));
    m_layout->addChild(UI::markedGraph(m_backend, m_transferGraph, GRAPH_HEIGHT, I18n::localize(I18n::TXT_KEY_GRAPH_TRANSFER), m_transferMaximum, SECONDS));
    m_layout->addChild(m_stats->element());
    m_layout->addChild(m_volumes);

    update(sampler);
}

CDiskView::~CDiskView() = default;

std::optional<std::reference_wrapper<const SDiskSample>> CDiskView::disk(const CSampler& sampler) const {
    const auto& DISKS = sampler.disks();
    const auto  IT    = std::ranges::find(DISKS, m_name, [](const auto& disk) { return disk.info.name; });

    return IT == DISKS.end() ? std::nullopt : std::optional{std::cref(*IT)};
}

std::string CDiskView::title() const {
    return I18n::localize(I18n::TXT_KEY_DISK_TITLE, {{"name", m_name}});
}

std::string CDiskView::subtitle(const CSampler& sampler) const {
    const auto DISK = disk(sampler);
    if (!DISK)
        return "";

    return std::format("{} · {}", diskType(DISK->get().info), Info::readablePercent(DISK->get().rates.active));
}

const CHistory& CDiskView::history(const CSampler& sampler) const {
    const auto DISK = disk(sampler);
    return DISK ? DISK->get().activeHistory : m_noHistory;
}

double CDiskView::previewMaximum(const CSampler& sampler) const {
    return 1;
}

SP<IElement> CDiskView::element() const {
    return m_layout;
}

void CDiskView::update(const CSampler& sampler) {
    const auto FOUND = disk(sampler);
    if (!FOUND)
        return;

    const auto& DISK    = FOUND->get();
    const auto  MAXIMUM = UI::niceMaximum(std::max(largest(DISK.readHistory), largest(DISK.writeHistory)), BYTE_BASE, MINIMUM_TRANSFER);

    m_model->setText(std::string{DISK.info.model});
    m_activeGraph->setHistory(DISK.activeHistory);
    m_transferGraph->setHistories({std::cref(DISK.readHistory), std::cref(DISK.writeHistory)}, MAXIMUM);
    m_transferMaximum->setText(Info::readableByteRate(MAXIMUM));

    const auto RESPONSE = DISK.rates.responseTime;

    m_stats->set(STAT_ACTIVE_TIME, Info::readablePercent(DISK.rates.active));
    m_stats->set(STAT_RESPONSE_TIME, RESPONSE ? I18n::localize(I18n::TXT_KEY_MILLISECONDS, {{"ms", std::format("{:.1f}", *RESPONSE)}}) : std::string{UNKNOWN});
    m_stats->set(STAT_READ_SPEED, Info::readableByteRate(DISK.rates.read));
    m_stats->set(STAT_WRITE_SPEED, Info::readableByteRate(DISK.rates.write));
    m_stats->set(STAT_CAPACITY, Info::readableSize(DISK.info.size));
    m_stats->set(STAT_TYPE, diskType(DISK.info));

    // SATA ones only have it with drivetemp
    m_stats->set(STAT_TEMPERATURE, DISK.temperature ? Info::readableTemperature(*DISK.temperature) : std::string{UNKNOWN});

    // of every disk together, it's not known for each
    const auto& PRESSURE = sampler.latest().ioPressure;
    m_stats->set(STAT_IO_STALLED, PRESSURE ? Info::readablePercent(PRESSURE->some) : std::string{UNKNOWN});

    updateVolumes(DISK);
}

void CDiskView::updateVolumes(const SDiskSample& disk) {
    const auto& VOLUMES = disk.info.volumes;

    // they're mounted and unmounted
    while (m_volumeLines.size() < VOLUMES.size()) {
        m_volumeLines.emplace_back(UI::detailsText(m_backend, true));
        m_shownVolumes.emplace_back();
        m_volumes->addChild(m_volumeLines.back());
    }

    while (m_volumeLines.size() > VOLUMES.size()) {
        m_volumes->removeChild(m_volumeLines.back());
        m_volumeLines.pop_back();
        m_shownVolumes.pop_back();
    }

    for (size_t i = 0; i < VOLUMES.size(); ++i) {
        const auto& VOLUME = VOLUMES[i];

        auto        text = I18n::localize(I18n::TXT_KEY_DISK_VOLUME,
                                          {
                                       {"mount", VOLUME.mountPoint},
                                       {"type", VOLUME.type},
                                       {"free", Info::readableSize(VOLUME.free)},
                                       {"total", Info::readableSize(VOLUME.total)},
                                   });

        // every new one is a new texture
        if (text == m_shownVolumes[i])
            continue;

        m_shownVolumes[i] = std::move(text);
        m_volumeLines[i]->setText(m_shownVolumes[i]);
    }
}
