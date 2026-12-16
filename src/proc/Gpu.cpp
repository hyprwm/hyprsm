#include "Gpu.hpp"
#include "File.hpp"
#include "Parse.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <utility>

#include <hyprutils/string/String.hpp>

constexpr std::string_view DRM = "/sys/class/drm";

constexpr auto             VENDORS = std::to_array<std::pair<std::string_view, std::string_view>>({
    {"0x1002", "AMD"},
    {"0x8086", "Intel"},
    {"0x10de", "NVIDIA"},
});

static std::string         trimmedFile(const std::filesystem::path& path) {
    return std::string{Hyprutils::String::trim(Proc::readFile(path).value_or(""))};
}

std::optional<uint64_t> Proc::parseCurrentClock(std::string_view levels) {
    for (const auto& line : lines(levels)) {
        const auto WORDS = words(line);
        if (WORDS.size() < 3 || WORDS[2] != "*")
            continue;

        // e.g. "1560Mhz"
        auto clock = WORDS[1];
        if (clock.ends_with("Mhz") || clock.ends_with("MHz"))
            clock.remove_suffix(3);

        return number(clock);
    }

    return std::nullopt;
}

std::string Proc::gpuVendor(std::string_view vendorId) {
    const auto IT = std::ranges::find(VENDORS, vendorId, &std::pair<std::string_view, std::string_view>::first);
    return std::string{IT == VENDORS.end() ? vendorId : IT->second};
}

std::vector<Proc::SGpu> Proc::readGpus() {
    std::vector<SGpu> result;
    std::error_code   ec;

    for (const auto& entry : std::filesystem::directory_iterator(DRM, ec)) {
        const auto NAME = entry.path().filename().string();

        // e.g. "card1", but not its outputs, like "card1-DP-1"
        if (!NAME.starts_with("card") || NAME.contains('-'))
            continue;

        const auto DEVICE = entry.path() / "device";
        const auto BUSY   = number(trimmedFile(DEVICE / "gpu_busy_percent"));
        if (!BUSY)
            continue;

        const auto field = [&DEVICE](std::string_view file) { return number(trimmedFile(DEVICE / file)).value_or(0); };

        result.emplace_back(SGpu{
            .name        = NAME,
            .device      = std::filesystem::canonical(DEVICE, ec).string(),
            .vendor      = gpuVendor(trimmedFile(DEVICE / "vendor")),
            .busy        = std::clamp(sc<double>(*BUSY) / 100, 0.0, 1.0),
            .vramUsed    = field("mem_info_vram_used"),
            .vramTotal   = field("mem_info_vram_total"),
            .gttUsed     = field("mem_info_gtt_used"),
            .gttTotal    = field("mem_info_gtt_total"),
            .clock       = parseCurrentClock(readFile(DEVICE / "pp_dpm_sclk").value_or("")),
            .memoryClock = parseCurrentClock(readFile(DEVICE / "pp_dpm_mclk").value_or("")),
        });
    }

    std::ranges::sort(result, {}, &SGpu::name);
    return result;
}
