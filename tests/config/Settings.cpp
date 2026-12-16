#include "config/Settings.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <filesystem>
#include <format>

using namespace Config;

TEST(Settings, parse) {
    const auto RESULT = parseSettings("# a comment\n"
                                      "interval = 2000\n"
                                      "  kernel_threads=true  \n"
                                      "broken line\n"
                                      " = nothing\n");

    EXPECT_EQ(RESULT, (std::map<std::string, std::string>{{"interval", "2000"}, {"kernel_threads", "true"}}));
}

TEST(Settings, serialize) {
    const std::map<std::string, std::string> SETTINGS = {{"a", "1"}, {"b", "x y"}};

    EXPECT_EQ(parseSettings(serializeSettings(SETTINGS)), SETTINGS);
}

// it's there the next time
TEST(Settings, remembered) {
    const auto PATH = std::filesystem::temp_directory_path() / std::format("hyprsm-test-{}", std::rand()) / "settings";

    {
        CSettings settings(PATH);
        EXPECT_EQ(settings.getInt("interval", 1000), 1000);

        settings.setInt("interval", 2000);
        settings.setBool("kernel_threads", true);
    }

    CSettings settings(PATH);
    EXPECT_EQ(settings.getInt("interval", 1000), 2000);
    EXPECT_TRUE(settings.getBool("kernel_threads", false));
    EXPECT_FALSE(settings.get("missing"));

    std::filesystem::remove_all(PATH.parent_path());
}
