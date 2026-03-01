#include "render/SkinService.hpp"

#include "utils/Base64.hpp"

#include <filesystem>
#include <fstream>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

namespace nova::render {

std::optional<SkinData> SkinService::fetchByNickname(const std::string& nickname) {
    auto profileRes = cpr::Get(cpr::Url{"https://api.mojang.com/users/profiles/minecraft/" + nickname});
    if (profileRes.status_code != 200) {
        return std::nullopt;
    }

    auto profileJson = nlohmann::json::parse(profileRes.text);
    const std::string uuid = profileJson.value("id", "");
    auto sessionRes = cpr::Get(cpr::Url{"https://sessionserver.mojang.com/session/minecraft/profile/" + uuid});
    if (sessionRes.status_code != 200) {
        return std::nullopt;
    }

    auto sessionJson = nlohmann::json::parse(sessionRes.text);
    const std::string textureProp = sessionJson["properties"][0].value("value", "");
    auto decoded = nova::utils::base64Decode(textureProp);
    auto texturesJson = nlohmann::json::parse(std::string(decoded.begin(), decoded.end()));
    const std::string skinUrl = texturesJson["textures"]["SKIN"].value("url", "");

    std::filesystem::create_directories("cache/skins");
    const std::string path = "cache/skins/" + uuid + ".png";
    if (!std::filesystem::exists(path)) {
        auto skinRes = cpr::Get(cpr::Url{skinUrl});
        if (skinRes.status_code == 200) {
            std::ofstream out(path, std::ios::binary);
            out.write(skinRes.text.data(), static_cast<std::streamsize>(skinRes.text.size()));
        }
    }

    return SkinData{uuid, skinUrl, path};
}

} // namespace nova::render
