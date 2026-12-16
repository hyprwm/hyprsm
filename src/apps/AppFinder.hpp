#pragma once

#include "Display.hpp"

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

// the processes connected to the display, which are what people would call apps. Works with any compositor, and Xwayland
class CAppFinder {
  public:
    // where the display is, from the environment
    CAppFinder();

    // the processes are only looked for again when the connections change, it takes looking through every fd
    const std::unordered_set<int32_t>& find();

  private:
    std::vector<std::string>    m_paths;
    Apps::SDisplayConnections   m_connections;
    std::unordered_set<int32_t> m_pids;
};
