#include "auth/MicrosoftAuth.hpp"

#include <chrono>
#include <thread>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

namespace nova::auth {

MicrosoftAuth::MicrosoftAuth(std::string clientId) : clientId_(std::move(clientId)) {}

std::optional<DeviceCodeResponse> MicrosoftAuth::beginDeviceFlow() const {
    auto response = cpr::Post(
        cpr::Url{"https://login.microsoftonline.com/consumers/oauth2/v2.0/devicecode"},
        cpr::Payload{{"client_id", clientId_}, {"scope", "XboxLive.signin offline_access"}});

    if (response.status_code != 200) {
        return std::nullopt;
    }

    const auto json = nlohmann::json::parse(response.text);
    return DeviceCodeResponse{
        json.value("device_code", ""),
        json.value("user_code", ""),
        json.value("verification_uri", ""),
        json.value("expires_in", 0),
        json.value("interval", 5)
    };
}

std::optional<std::string> MicrosoftAuth::pollForAccessToken(const DeviceCodeResponse& flow) const {
    const auto timeout = std::chrono::steady_clock::now() + std::chrono::seconds(flow.expiresIn);

    while (std::chrono::steady_clock::now() < timeout) {
        auto response = cpr::Post(
            cpr::Url{"https://login.microsoftonline.com/consumers/oauth2/v2.0/token"},
            cpr::Payload{{"grant_type", "urn:ietf:params:oauth:grant-type:device_code"},
                         {"client_id", clientId_},
                         {"device_code", flow.deviceCode}});

        if (response.status_code == 200) {
            const auto json = nlohmann::json::parse(response.text);
            return json.value("access_token", "");
        }

        std::this_thread::sleep_for(std::chrono::seconds(flow.interval));
    }

    return std::nullopt;
}

} // namespace nova::auth
