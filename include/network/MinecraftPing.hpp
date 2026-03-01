#pragma once

#include <optional>
#include <string>

namespace nova::network {

struct ServerStatus {
    std::string motd;
    int onlinePlayers{};
    int maxPlayers{};
    int pingMs{};
};

class MinecraftPing {
public:
    static std::optional<ServerStatus> ping(const std::string& host, int port = 25565);
};

} // namespace nova::network
