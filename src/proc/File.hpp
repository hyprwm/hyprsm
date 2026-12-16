#pragma once

#include <optional>
#include <string>

namespace Proc {
    // all of it, read until the end: /proc files say they're empty
    std::optional<std::string> readFile(const std::string& path);
}
