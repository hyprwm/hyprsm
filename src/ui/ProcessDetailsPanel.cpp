#include "ProcessDetailsPanel.hpp"
#include "Details.hpp"
#include "Shorten.hpp"
#include "Stats.hpp"

#include "../i18n/Engine.hpp"
#include "../info/Readable.hpp"
#include "../proc/ProcessDetails.hpp"

#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;

constexpr size_t STAT_COLUMNS = 4;
constexpr size_t GAP          = 12;
constexpr size_t LINE_GAP     = 4;
constexpr float  PADDING      = 12;

// of what's always there, the rest is added to it
constexpr double BASE_HEIGHT = 414;

// in characters, a command line can be very long
constexpr size_t MAX_LINE_LENGTH = 160;

// what's not known, e.g. someone else's files
constexpr std::string_view UNKNOWN = "—";

// in the order they're shown
//NOLINTNEXTLINE
enum eStat : uint8_t {
    STAT_STATE = 0,
    STAT_RUNNING_FOR,
    STAT_CPU_TIME,
    STAT_THREADS,
    STAT_PRIORITY,
    STAT_NICE,
    STAT_POLICY,
    STAT_PARENT,
    STAT_PRIVATE_MEMORY,
    STAT_FILE_MEMORY,
    STAT_SHARED_MEMORY,
    STAT_SWAP,
    STAT_VIRTUAL_MEMORY,
    STAT_PEAK_MEMORY,
    STAT_READ,
    STAT_WRITTEN,
    STAT_OPEN_FILES,
    STAT_OOM_SCORE,
    STAT_SWITCHES,
};

//NOLINTNEXTLINE
enum eLine : uint8_t {
    LINE_COMMAND = 0,
    LINE_EXECUTABLE,
    LINE_DIRECTORY,
    LINE_UNIT,
    LINE_CONTAINER,
};

std::string UI::processState(char state) {
    std::optional<I18n::eTextKeys> key;

    switch (state) {
        case 'R': key = I18n::TXT_KEY_STATE_RUNNING; break;
        case 'S': key = I18n::TXT_KEY_STATE_SLEEPING; break;
        case 'D': key = I18n::TXT_KEY_STATE_WAITING; break;
        case 'Z': key = I18n::TXT_KEY_STATE_ZOMBIE; break;
        case 'T':
        case 't': key = I18n::TXT_KEY_STATE_STOPPED; break;
        case 'I': key = I18n::TXT_KEY_STATE_IDLE; break;
        default: break;
    }

    return key ? std::format("{} ({})", I18n::localize(*key), state) : std::string{state};
}

std::string UI::schedulingPolicy(uint32_t policy) {
    switch (policy) {
        case 0: return "SCHED_OTHER";
        case 1: return "SCHED_FIFO";
        case 2: return "SCHED_RR";
        case 3: return "SCHED_BATCH";
        case 5: return "SCHED_IDLE";
        case 6: return "SCHED_DEADLINE";
        default: return std::to_string(policy);
    }
}

std::string UI::containerName(const Proc::SContainer& container) {
    switch (container.kind) {
        case Proc::CONTAINER_FLATPAK: return std::format("Flatpak ({})", container.name);
        case Proc::CONTAINER_PODMAN: return std::format("Podman ({})", container.name);
        case Proc::CONTAINER_DOCKER: return std::format("Docker ({})", container.name);
        default: return container.name;
    }
}

CProcessDetailsPanel::CProcessDetailsPanel(SP<IBackend> backend) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, BASE_HEIGHT}})
                       ->commence();
    m_background->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    m_height = BASE_HEIGHT;

    const auto LAYOUT =
        CColumnLayoutBuilder::begin()->gap(GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})->commence();
    LAYOUT->setMargin(PADDING);

    m_stats = makeUnique<CStats>(
        backend,
        std::vector<std::string>{
            I18n::localize(I18n::TXT_KEY_DETAILS_STATE),          I18n::localize(I18n::TXT_KEY_DETAILS_RUNNING_FOR), I18n::localize(I18n::TXT_KEY_DETAILS_CPU_TIME),
            I18n::localize(I18n::TXT_KEY_STAT_THREADS),           I18n::localize(I18n::TXT_KEY_DETAILS_PRIORITY),    I18n::localize(I18n::TXT_KEY_DETAILS_NICE),
            I18n::localize(I18n::TXT_KEY_DETAILS_POLICY),         I18n::localize(I18n::TXT_KEY_DETAILS_PARENT),      I18n::localize(I18n::TXT_KEY_DETAILS_PRIVATE_MEMORY),
            I18n::localize(I18n::TXT_KEY_DETAILS_FILE_MEMORY),    I18n::localize(I18n::TXT_KEY_STAT_SHARED),         I18n::localize(I18n::TXT_KEY_UTILIZATION_SWAP),
            I18n::localize(I18n::TXT_KEY_DETAILS_VIRTUAL_MEMORY), I18n::localize(I18n::TXT_KEY_DETAILS_PEAK_MEMORY), I18n::localize(I18n::TXT_KEY_DETAILS_READ),
            I18n::localize(I18n::TXT_KEY_DETAILS_WRITTEN),        I18n::localize(I18n::TXT_KEY_DETAILS_OPEN_FILES),  I18n::localize(I18n::TXT_KEY_DETAILS_OOM_SCORE),
            I18n::localize(I18n::TXT_KEY_DETAILS_SWITCHES),
        },
        STAT_COLUMNS);

    LAYOUT->addChild(m_stats->element());

    // closer together, they're one after the other
    const auto LINES =
        CColumnLayoutBuilder::begin()->gap(LINE_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    for (auto& line : m_lines) {
        line = UI::detailsText(WEAK, true);
        LINES->addChild(line);
    }

    LAYOUT->addChild(LINES);

    m_background->addChild(LAYOUT);
}

CProcessDetailsPanel::~CProcessDetailsPanel() = default;

SP<IElement> CProcessDetailsPanel::element() const {
    return m_background;
}

void CProcessDetailsPanel::update(const Proc::SProcessDetails& details, std::optional<double> uptime) {
    const auto& SCHEDULING = details.scheduling;
    const auto& MEMORY     = details.memory;
    const auto  STARTED    = Proc::jiffiesToSeconds(SCHEDULING.startTime);

    m_stats->set(STAT_STATE, UI::processState(SCHEDULING.state));
    m_stats->set(STAT_RUNNING_FOR, uptime && *uptime >= STARTED ? Info::readableDuration(*uptime - STARTED) : std::string{UNKNOWN});
    m_stats->set(STAT_CPU_TIME, Info::readableDuration(Proc::jiffiesToSeconds(SCHEDULING.cpuTime)));
    m_stats->set(STAT_THREADS, std::to_string(SCHEDULING.threads));
    m_stats->set(STAT_PRIORITY, std::to_string(SCHEDULING.priority));
    m_stats->set(STAT_NICE, std::to_string(SCHEDULING.nice));
    m_stats->set(STAT_POLICY, UI::schedulingPolicy(SCHEDULING.policy));
    m_stats->set(STAT_PARENT, std::to_string(SCHEDULING.parent));

    m_stats->set(STAT_PRIVATE_MEMORY, Info::readableSize(MEMORY.residentAnonymous));
    m_stats->set(STAT_FILE_MEMORY, Info::readableSize(MEMORY.residentFile));
    m_stats->set(STAT_SHARED_MEMORY, Info::readableSize(MEMORY.residentShared));
    m_stats->set(STAT_SWAP, Info::readableSize(MEMORY.swap));
    m_stats->set(STAT_VIRTUAL_MEMORY, Info::readableSize(MEMORY.virtualSize));
    m_stats->set(STAT_PEAK_MEMORY, Info::readableSize(MEMORY.peakResident));

    m_stats->set(STAT_READ, details.io ? Info::readableSize(details.io->read) : std::string{UNKNOWN});
    m_stats->set(STAT_WRITTEN, details.io ? Info::readableSize(details.io->written) : std::string{UNKNOWN});
    m_stats->set(STAT_OPEN_FILES, details.openFiles ? std::to_string(*details.openFiles) : std::string{UNKNOWN});
    m_stats->set(STAT_OOM_SCORE, details.oomScore ? std::to_string(*details.oomScore) : std::string{UNKNOWN});
    m_stats->set(STAT_SWITCHES, std::format("{} / {}", MEMORY.voluntarySwitches, MEMORY.involuntarySwitches));

    // kernel threads have no command line
    const auto orUnknown = [](const std::string& text) { return text.empty() ? std::string{UNKNOWN} : UI::shorten(text, MAX_LINE_LENGTH); };

    setLine(LINE_COMMAND, I18n::localize(I18n::TXT_KEY_DETAILS_COMMAND, {{"command", orUnknown(details.commandLine)}}));
    setLine(LINE_EXECUTABLE, I18n::localize(I18n::TXT_KEY_DETAILS_EXECUTABLE, {{"path", orUnknown(details.executable)}}));
    setLine(LINE_DIRECTORY, I18n::localize(I18n::TXT_KEY_DETAILS_DIRECTORY, {{"path", orUnknown(details.workingDirectory)}}));
    setLine(LINE_UNIT, I18n::localize(I18n::TXT_KEY_DETAILS_UNIT, {{"unit", orUnknown(details.unit)}}));
    setLine(LINE_CONTAINER, I18n::localize(I18n::TXT_KEY_DETAILS_CONTAINER, {{"container", details.container ? UI::containerName(*details.container) : std::string{UNKNOWN}}}));
}

double CProcessDetailsPanel::height() const {
    return m_height;
}

void CProcessDetailsPanel::setPosition(double y) {
    // every move is another layout
    if (m_y == y)
        return;

    m_y = y;
    m_background->setAbsolutePosition({0.0, y});
}

void CProcessDetailsPanel::setLine(size_t index, std::string&& text) {
    if (m_shownLines[index] == text)
        return;

    m_shownLines[index] = std::move(text);
    m_lines[index]->setText(m_shownLines[index]);
}
