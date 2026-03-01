#include "network/MinecraftPing.hpp"

#include <chrono>
#include <cstring>
#include <vector>

#include <nlohmann/json.hpp>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace nova::network {

static void writeVarInt(std::vector<uint8_t>& out, int value) {
    do {
        uint8_t temp = value & 0x7F;
        value >>= 7;
        if (value != 0) temp |= 0x80;
        out.push_back(temp);
    } while (value != 0);
}

std::optional<ServerStatus> MinecraftPing::ping(const std::string& host, int port) {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* result = nullptr;
    if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &result) != 0) {
        return std::nullopt;
    }

    int sock = static_cast<int>(socket(result->ai_family, result->ai_socktype, result->ai_protocol));
    if (sock < 0 || connect(sock, result->ai_addr, result->ai_addrlen) != 0) {
        freeaddrinfo(result);
        return std::nullopt;
    }
    freeaddrinfo(result);

    std::vector<uint8_t> packet;
    std::vector<uint8_t> handshake;
    writeVarInt(handshake, 0);
    writeVarInt(handshake, 765);
    writeVarInt(handshake, static_cast<int>(host.size()));
    handshake.insert(handshake.end(), host.begin(), host.end());
    handshake.push_back(static_cast<uint8_t>((port >> 8) & 0xFF));
    handshake.push_back(static_cast<uint8_t>(port & 0xFF));
    writeVarInt(handshake, 1);
    writeVarInt(packet, static_cast<int>(handshake.size()));
    packet.insert(packet.end(), handshake.begin(), handshake.end());

    send(sock, reinterpret_cast<const char*>(packet.data()), packet.size(), 0);
    uint8_t request[] = {0x01, 0x00};
    send(sock, reinterpret_cast<const char*>(request), sizeof(request), 0);

    auto start = std::chrono::steady_clock::now();
    uint8_t buffer[4096];
    const int len = recv(sock, reinterpret_cast<char*>(buffer), sizeof(buffer), 0);
    auto end = std::chrono::steady_clock::now();
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif
    if (len <= 0) {
        return std::nullopt;
    }

    std::string payload(reinterpret_cast<char*>(buffer), reinterpret_cast<char*>(buffer + len));
    const auto startBrace = payload.find('{');
    const auto endBrace = payload.rfind('}');
    if (startBrace == std::string::npos || endBrace == std::string::npos) {
        return std::nullopt;
    }

    auto json = nlohmann::json::parse(payload.substr(startBrace, endBrace - startBrace + 1));
    ServerStatus status;
    status.motd = json["description"].is_object() ? json["description"].value("text", "") : json["description"].get<std::string>();
    status.onlinePlayers = json["players"].value("online", 0);
    status.maxPlayers = json["players"].value("max", 0);
    status.pingMs = static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count());
    return status;
}

} // namespace nova::network
