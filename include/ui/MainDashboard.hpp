#pragma once

#include <array>
#include <string>

#include "core/SettingsManager.hpp"
#include "network/WeatherService.hpp"
#include "render/SkinPreviewRenderer.hpp"

namespace nova::ui {

class MainDashboard {
public:
    MainDashboard(core::SettingsManager& settings, network::WeatherService& weather);
    void render(float dt, float fps);

private:
    std::string russianDate() const;
    std::string permTime() const;

    core::SettingsManager& settings_;
    network::WeatherService& weather_;
    render::SkinPreviewRenderer skinPreview_;
    std::array<char, 256> serverIp_{};
    std::array<char, 64> nickname_{};
    std::array<char, 32> version_{};
    float animationAlpha_ = 0.0f;
    bool initialized_ = false;
};

} // namespace nova::ui
