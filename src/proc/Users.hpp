#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

// names of users, each looked up once
class CUsers {
  public:
    // the uid itself if it has no name
    const std::string& name(uint32_t uid);

  private:
    std::unordered_map<uint32_t, std::string> m_names;
};
