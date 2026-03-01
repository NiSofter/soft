#pragma once

#include <optional>
#include <string>

namespace nova::auth {

struct DeviceCodeResponse {
    std::string deviceCode;
    std::string userCode;
    std::string verificationUri;
    int expiresIn{};
    int interval{};
};

class MicrosoftAuth {
public:
    explicit MicrosoftAuth(std::string clientId);

    std::optional<DeviceCodeResponse> beginDeviceFlow() const;
    std::optional<std::string> pollForAccessToken(const DeviceCodeResponse& flow) const;

private:
    std::string clientId_;
};

} // namespace nova::auth
