#include "core/Launcher.hpp"

#include <cstdlib>
#include <sstream>

namespace nova::core {

bool Launcher::launchMinecraft(const std::string& minecraftDir,
                               const std::string& version,
                               const std::string& serverIp,
                               const std::string& accessToken) {
    std::stringstream cmd;
    cmd << "java -jar \"" << minecraftDir << "/versions/" << version << "/" << version << ".jar\"";
    cmd << " --accessToken \"" << accessToken << "\"";
    if (!serverIp.empty()) {
        cmd << " --server " << serverIp;
    }
#ifdef _WIN32
    cmd << " >nul 2>&1";
#else
    cmd << " >/dev/null 2>&1 &";
#endif
    return std::system(cmd.str().c_str()) == 0;
}

} // namespace nova::core
