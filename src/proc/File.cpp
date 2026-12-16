#include "File.hpp"

#include <fstream>
#include <ios>
#include <iterator>

std::optional<std::string> Proc::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file)
        return std::nullopt;

    // some sysfs files fail when they're read, e.g. the speed of a network that's down
    try {
        return std::string{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};
    } catch (const std::ios_base::failure&) { return std::nullopt; }
}
