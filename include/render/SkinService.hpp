#pragma once

#include <optional>
#include <string>

namespace nova::render {

struct SkinData {
    std::string uuid;
    std::string skinUrl;
    std::string cachePath;
};

class SkinService {
public:
    static std::optional<SkinData> fetchByNickname(const std::string& nickname);
};

} // namespace nova::render
