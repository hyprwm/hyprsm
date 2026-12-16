#include "File.hpp"

#include <fstream>
#include <iterator>

std::optional<std::string> Proc::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file)
        return std::nullopt;

    return std::string{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};
}
