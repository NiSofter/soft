#pragma once

#include <string>

namespace nova::core {

class Launcher {
public:
    static bool launchMinecraft(const std::string& minecraftDir,
                                const std::string& version,
                                const std::string& serverIp,
                                const std::string& accessToken);
};

} // namespace nova::core
