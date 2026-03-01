#pragma once

#include <string>

namespace nova::utils {

class SecureStorage {
public:
    static bool saveEncrypted(const std::string& path, const std::string& payload);
    static std::string loadDecrypted(const std::string& path);
};

} // namespace nova::utils
