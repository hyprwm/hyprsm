#include "Users.hpp"

#include <vector>

#include <pwd.h>

// plenty for a name and the rest of the entry
constexpr size_t BUFFER_SIZE = 16384;

// not /etc/passwd, users can come from elsewhere, e.g. LDAP
static std::string lookUp(uint32_t uid) {
    passwd            entry = {};
    passwd*           found = nullptr;
    std::vector<char> buffer(BUFFER_SIZE);

    if (getpwuid_r(uid, &entry, buffer.data(), buffer.size(), &found) != 0 || !found)
        return std::to_string(uid);

    return found->pw_name;
}

const std::string& CUsers::name(uint32_t uid) {
    if (const auto IT = m_names.find(uid); IT != m_names.end())
        return IT->second;

    return m_names.emplace(uid, lookUp(uid)).first->second;
}
