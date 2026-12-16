#include "Disks.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <filesystem>
#include <unordered_set>

#include <hyprutils/string/String.hpp>

#include <sys/statvfs.h>

constexpr std::string_view BLOCK = "/sys/block";

// in diskstats, sectors are always this big, whatever the disk's are
constexpr uint64_t SECTOR_SIZE = 512;

// in a line of /proc/diskstats, after the major and minor numbers
constexpr size_t NAME_WORD          = 2;
constexpr size_t READS_WORD         = 3;
constexpr size_t SECTORS_READ_WORD  = 5;
constexpr size_t READ_TIME_WORD     = 6;
constexpr size_t WRITES_WORD        = 7;
constexpr size_t SECTORS_WRITE_WORD = 9;
constexpr size_t WRITE_TIME_WORD    = 10;
constexpr size_t BUSY_TIME_WORD     = 12;

// in a line of mountinfo, before the " - " that's followed by the type
constexpr size_t             DEVICE_WORD      = 2;
constexpr size_t             MOUNT_POINT_WORD = 4;

std::vector<Proc::SDiskStat> Proc::parseDiskStats(std::string_view diskstats) {
    std::vector<SDiskStat> result;

    for (const auto& line : lines(diskstats)) {
        const auto WORDS = words(line);
        if (WORDS.size() <= BUSY_TIME_WORD)
            continue;

        const auto field = [&WORDS](size_t index) { return number(WORDS[index]).value_or(0); };

        result.emplace_back(SDiskStat{
            .name         = std::string{WORDS[NAME_WORD]},
            .readBytes    = field(SECTORS_READ_WORD) * SECTOR_SIZE,
            .writtenBytes = field(SECTORS_WRITE_WORD) * SECTOR_SIZE,
            .reads        = field(READS_WORD),
            .writes       = field(WRITES_WORD),
            .readTime     = field(READ_TIME_WORD),
            .writeTime    = field(WRITE_TIME_WORD),
            .busyTime     = field(BUSY_TIME_WORD),
        });
    }

    return result;
}

// e.g. "/mnt/a b" for "/mnt/a\040b"
static std::string unescape(std::string_view text) {
    std::string result;

    for (size_t i = 0; i < text.size(); ++i) {
        const auto OCTAL = text.substr(i + 1, 3);

        if (text[i] == '\\' && OCTAL.size() == 3 && std::ranges::all_of(OCTAL, [](char c) { return c >= '0' && c <= '7'; })) {
            result += sc<char>(((OCTAL[0] - '0') * 64) + ((OCTAL[1] - '0') * 8) + (OCTAL[2] - '0'));
            i += 3;
            continue;
        }

        result += text[i];
    }

    return result;
}

std::vector<Proc::SMount> Proc::parseMountInfo(std::string_view mountinfo) {
    std::vector<SMount> result;

    for (const auto& line : lines(mountinfo)) {
        const auto WORDS     = words(line);
        const auto SEPARATOR = std::ranges::find(WORDS, "-");
        if (WORDS.size() <= MOUNT_POINT_WORD || SEPARATOR == WORDS.end() || SEPARATOR + 1 == WORDS.end())
            continue;

        result.emplace_back(SMount{
            .device     = std::string{WORDS[DEVICE_WORD]},
            .mountPoint = unescape(WORDS[MOUNT_POINT_WORD]),
            .type       = std::string{*(SEPARATOR + 1)},
        });
    }

    return result;
}

static std::string trimmedFile(const std::filesystem::path& path) {
    return std::string{Hyprutils::String::trim(Proc::readFile(path).value_or(""))};
}

std::vector<std::string> Proc::physicalDisks() {
    std::vector<std::string> result;
    std::error_code          ec;

    for (const auto& entry : std::filesystem::directory_iterator(BLOCK, ec)) {
        // loops, zram and device mapper ones have no device. Empty drives have no size
        if (!std::filesystem::exists(entry.path() / "device", ec) || number(trimmedFile(entry.path() / "size")).value_or(0) == 0)
            continue;

        result.emplace_back(entry.path().filename().string());
    }

    std::ranges::sort(result);
    return result;
}

std::vector<Proc::SDiskStat> Proc::readDiskStats() {
    return parseDiskStats(readFile("/proc/diskstats").value_or(""));
}

// e.g. "259:2" for every partition of it, and what's made of them, like an encrypted one
static std::unordered_set<std::string> deviceNumbers(const std::filesystem::path& disk) {
    std::unordered_set<std::string> result = {trimmedFile(disk / "dev")};
    std::error_code                 ec;

    const auto                      addHolders = [&result, &ec](const std::filesystem::path& device) {
        for (const auto& holder : std::filesystem::directory_iterator(device / "holders", ec)) {
            result.emplace(trimmedFile(std::filesystem::path{BLOCK} / holder.path().filename() / "dev"));
        }
    };

    addHolders(disk);

    for (const auto& entry : std::filesystem::directory_iterator(disk, ec)) {
        if (!std::filesystem::exists(entry.path() / "partition", ec))
            continue;

        result.emplace(trimmedFile(entry.path() / "dev"));
        addHolders(entry.path());
    }

    return result;
}

std::optional<Proc::SDiskInfo> Proc::readDiskInfo(const std::string& name) {
    const auto DISK = std::filesystem::path{BLOCK} / name;
    const auto SIZE = number(trimmedFile(DISK / "size"));
    if (!SIZE)
        return std::nullopt;

    SDiskInfo info = {
        .name       = name,
        .model      = trimmedFile(DISK / "device/model"),
        .size       = *SIZE * SECTOR_SIZE,
        .rotational = trimmedFile(DISK / "queue/rotational") == "1",
    };

    std::error_code ec;
    info.device = std::filesystem::canonical(DISK / "device", ec).string();

    const auto                      DEVICES = deviceNumbers(DISK);
    std::unordered_set<std::string> seen;

    // a device can be mounted more than once, e.g. a subvolume. The first one is where it's mounted itself
    for (const auto& mount : parseMountInfo(readFile("/proc/self/mountinfo").value_or(""))) {
        if (!DEVICES.contains(mount.device) || !seen.emplace(mount.device).second)
            continue;

        struct statvfs stats = {};
        if (statvfs(mount.mountPoint.c_str(), &stats) != 0)
            continue;

        info.volumes.emplace_back(SVolume{
            .mountPoint = mount.mountPoint,
            .type       = mount.type,
            .total      = stats.f_blocks * stats.f_frsize,
            .free       = stats.f_bavail * stats.f_frsize,
        });
    }

    std::ranges::sort(info.volumes, {}, &SVolume::mountPoint);
    return info;
}
