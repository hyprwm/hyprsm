#include "UtilizationPage.hpp"
#include "BatteryView.hpp"
#include "CpuView.hpp"
#include "DeviceButton.hpp"
#include "DiskView.hpp"
#include "GpuView.hpp"
#include "MemoryView.hpp"
#include "NetworkView.hpp"
#include "SensorsView.hpp"
#include "SwapView.hpp"

#include "../sampler/Sampler.hpp"

#include <algorithm>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Null.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr size_t GAP           = 10;
constexpr size_t SIDEBAR_GAP   = 4;
constexpr double SIDEBAR_WIDTH = 260;
constexpr float  PADDING       = 4;

// between the sidebar and the details
constexpr double DIVIDER_WIDTH = 1;

// of hyprtoolkit's scrollbar, with a bit of space
constexpr double SCROLLBAR_ROOM = 12;

CUtilizationPage::CUtilizationPage(SP<IBackend> backend, WP<CSampler> sampler) : m_backend(backend), m_sampler(sampler) {
    m_layout = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    m_layout->setMargin(PADDING);

    // there can be more parts than fit, e.g. with a few disks
    const auto SIDEBAR_SCROLL = CScrollAreaBuilder::begin()
                                    ->scrollY(true)
                                    ->showScrollbar(true)
                                    ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {SIDEBAR_WIDTH + SCROLLBAR_ROOM, 1.0}})
                                    ->commence();

    m_sidebar = CColumnLayoutBuilder::begin()->gap(SIDEBAR_GAP)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_AUTO, {SIDEBAR_WIDTH, 1.0}})->commence();
    SIDEBAR_SCROLL->addChild(m_sidebar);

    // whatever the sidebar leaves, there can be a lot of cores
    const auto SCROLL =
        CScrollAreaBuilder::begin()->scrollY(true)->showScrollbar(true)->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {0.0, 1.0}})->commence();
    SCROLL->setGrow(true);

    m_details = CColumnLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_AUTO, {0.0, 1.0}})->commence();
    m_details->setGrow(true);

    // the scrollbar goes over the end of what's laid out by itself, there's room for it instead. As much is before it, so the divider is in the middle
    const auto CONTENT = CRowLayoutBuilder::begin()->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    CONTENT->addChild(CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SCROLLBAR_ROOM, 1.0}})->commence());
    CONTENT->addChild(m_details);
    CONTENT->addChild(CNullBuilder::begin()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SCROLLBAR_ROOM, 1.0}})->commence());

    SCROLL->addChild(CONTENT);

    const auto WEAK    = WP<IBackend>{backend};
    const auto DIVIDER = CRectangleBuilder::begin()
                             ->color([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                             ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_PERCENT, {DIVIDER_WIDTH, 1.0}})
                             ->commence();

    m_layout->addChild(SIDEBAR_SCROLL);
    m_layout->addChild(DIVIDER);
    m_layout->addChild(SCROLL);

    m_sampledListener = sampler->m_events.sampled.listen([this] { update(); });
    update();
}

CUtilizationPage::~CUtilizationPage() = default;

SP<IElement> CUtilizationPage::element() const {
    return m_layout;
}

std::vector<CUtilizationPage::SWantedPart> CUtilizationPage::wantedParts() const {
    const auto               BACKEND = m_backend.lock();
    const auto&              SAMPLER = *m_sampler;

    std::vector<SWantedPart> result = {
        {.key = "cpu", .make = [BACKEND, &SAMPLER] { return UP<IUtilizationView>{makeUnique<CCpuView>(BACKEND, SAMPLER)}; }},
        {.key = "memory", .make = [BACKEND, &SAMPLER] { return UP<IUtilizationView>{makeUnique<CMemoryView>(BACKEND, SAMPLER)}; }},
    };

    // without swap, there's nothing to show
    if (const auto& MEMORY = SAMPLER.latest().memory; MEMORY && MEMORY->swapTotal > 0)
        result.emplace_back(SWantedPart{.key = "swap", .make = [BACKEND, &SAMPLER] { return UP<IUtilizationView>{makeUnique<CSwapView>(BACKEND, SAMPLER)}; }});

    for (const auto& gpu : SAMPLER.gpus()) {
        result.emplace_back(SWantedPart{
            .key  = "gpu:" + gpu.gpu.name,
            .make = [BACKEND, &SAMPLER, name = gpu.gpu.name] { return UP<IUtilizationView>{makeUnique<CGpuView>(BACKEND, SAMPLER, name)}; },
        });
    }

    for (const auto& disk : SAMPLER.disks()) {
        result.emplace_back(SWantedPart{
            .key  = "disk:" + disk.info.name,
            .make = [BACKEND, &SAMPLER, name = disk.info.name] { return UP<IUtilizationView>{makeUnique<CDiskView>(BACKEND, SAMPLER, name)}; },
        });
    }

    // virtual ones only when they're asked for, there's a lot of them with e.g. docker
    for (const auto& interface : SAMPLER.interfaces()) {
        if (!interface.info.physical && !m_showVirtualInterfaces)
            continue;

        result.emplace_back(SWantedPart{
            .key  = "net:" + interface.info.name,
            .make = [BACKEND, &SAMPLER, name = interface.info.name] { return UP<IUtilizationView>{makeUnique<CNetworkView>(BACKEND, SAMPLER, name)}; },
        });
    }

    for (const auto& battery : SAMPLER.batteries()) {
        result.emplace_back(SWantedPart{
            .key  = "battery:" + battery.battery.name,
            .make = [BACKEND, &SAMPLER, name = battery.battery.name] { return UP<IUtilizationView>{makeUnique<CBatteryView>(BACKEND, SAMPLER, name)}; },
        });
    }

    // e.g. in a virtual machine there's none
    const auto READS = [](const Proc::SHwmon& hwmon) { return !hwmon.temperatures.empty() || !hwmon.fans.empty() || hwmon.power; };
    if (std::ranges::any_of(SAMPLER.latest().hwmons, READS))
        result.emplace_back(SWantedPart{.key = "sensors", .make = [BACKEND, &SAMPLER] { return UP<IUtilizationView>{makeUnique<CSensorsView>(BACKEND, SAMPLER)}; }});

    return result;
}

void CUtilizationPage::setShowVirtualInterfaces(bool show) {
    m_showVirtualInterfaces = show;
    update();
}

void CUtilizationPage::rebuild() {
    m_parts.clear();
    m_sidebar->clearChildren();
    m_details->clearChildren();

    syncParts();
}

void CUtilizationPage::syncParts() {
    auto wanted = wantedParts();

    if (std::ranges::equal(wanted, m_parts, [](const auto& a, const auto& b) { return a.key == b.key; }))
        return;

    std::vector<SPart> parts;

    for (auto& part : wanted) {
        // the ones that were there already keep what they had
        const auto IT = std::ranges::find(m_parts, part.key, &SPart::key);
        if (IT != m_parts.end()) {
            parts.emplace_back(std::move(*IT));
            continue;
        }

        auto view   = part.make();
        auto button = makeUnique<CDeviceButton>(m_backend.lock(), view->title(), [this, key = part.key] { select(key); });
        parts.emplace_back(SPart{.key = std::move(part.key), .view = std::move(view), .button = std::move(button)});
    }

    m_parts = std::move(parts);

    m_sidebar->clearChildren();
    for (const auto& part : m_parts) {
        m_sidebar->addChild(part.button->element());
    }

    // the one that was picked, unless it's gone
    select(std::ranges::contains(m_parts, m_selected, &SPart::key) ? m_selected : m_parts.front().key);
}

void CUtilizationPage::select(const std::string& key) {
    const auto IT = std::ranges::find(m_parts, key, &SPart::key);
    if (IT == m_parts.end())
        return;

    m_selected = key;

    for (const auto& part : m_parts) {
        part.button->setSelected(part.key == key);
    }

    m_details->clearChildren();
    m_details->addChild(IT->view->element());
    IT->view->update(*m_sampler);
}

void CUtilizationPage::update() {
    const auto& SAMPLER = *m_sampler;

    syncParts();

    for (auto& part : m_parts) {
        part.button->setSubtitle(part.view->subtitle(SAMPLER));
        part.button->setHistory(part.view->history(SAMPLER), part.view->previewMaximum(SAMPLER));

        // the others aren't shown
        if (part.key == m_selected)
            part.view->update(SAMPLER);
    }
}
