#include "ui/MainDashboard.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <ctime>

#include <imgui.h>

#include "core/Launcher.hpp"
#include "network/MinecraftPing.hpp"
#include "render/SkinService.hpp"

namespace nova::ui {

MainDashboard::MainDashboard(core::SettingsManager& settings, network::WeatherService& weather)
    : settings_(settings), weather_(weather) {
    std::strncpy(serverIp_.data(), "mc.hypixel.net", serverIp_.size() - 1);
    std::strncpy(nickname_.data(), "Notch", nickname_.size() - 1);
    auto version = settings.get<std::string>("minecraft_version", "1.20.6");
    std::strncpy(version_.data(), version.c_str(), version_.size() - 1);
}

std::string MainDashboard::permTime() const {
    using namespace std::chrono;
    const auto now = system_clock::now() + hours(5);
    std::time_t tt = system_clock::to_time_t(now);
    std::tm tm = *std::gmtime(&tt);
    char buffer[6];
    std::strftime(buffer, sizeof(buffer), "%H:%M", &tm);
    return buffer;
}

std::string MainDashboard::russianDate() const {
    static const char* weekdays[] = {"Вс", "Пн", "Вт", "Ср", "Чт", "Пт", "Сб"};
    static const char* months[] = {"Января", "Февраля", "Марта", "Апреля", "Мая", "Июня", "Июля", "Августа", "Сентября", "Октября", "Ноября", "Декабря"};

    using namespace std::chrono;
    const auto now = system_clock::now() + hours(5);
    std::time_t tt = system_clock::to_time_t(now);
    std::tm tm = *std::gmtime(&tt);
    return std::string(weekdays[tm.tm_wday]) + ". " + std::to_string(tm.tm_mday) + " " + months[tm.tm_mon] + " " + std::to_string(1900 + tm.tm_year);
}

void MainDashboard::render(float dt, float fps) {
    if (!initialized_) {
        skinPreview_.initialize();
        initialized_ = true;
    }

    const float speed = settings_.get<float>("animation_speed", 1.0f);
    animationAlpha_ = std::min(1.0f, animationAlpha_ + dt * speed);

    ImGui::SetNextWindowBgAlpha(0.88f * animationAlpha_);
    ImGui::Begin("Nova Launcher", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);

    ImGui::Text("%s", permTime().c_str());
    ImGui::Text("%s", russianDate().c_str());
    ImGui::Text("Perm temperature: %s", weather_.currentTemperature().c_str());
    ImGui::Separator();

    ImGui::Text("Server IP");
    ImGui::InputText("##server", serverIp_.data(), serverIp_.size());
    if (ImGui::Button("Ping")) {
        auto status = network::MinecraftPing::ping(serverIp_.data());
        if (status) {
            ImGui::OpenPopup("status");
        }
    }

    if (ImGui::BeginPopup("status")) {
        auto status = network::MinecraftPing::ping(serverIp_.data());
        if (status) {
            ImGui::Text("MOTD: %s", status->motd.c_str());
            ImGui::Text("Players: %d/%d", status->onlinePlayers, status->maxPlayers);
            ImGui::Text("Ping: %d ms", status->pingMs);
        }
        ImGui::EndPopup();
    }

    ImGui::InputText("Nickname", nickname_.data(), nickname_.size());
    if (ImGui::Button("Load skin")) {
        if (auto skin = render::SkinService::fetchByNickname(nickname_.data())) {
            skinPreview_.loadSkinTexture(skin->cachePath);
        }
    }

    ImGui::Text("FPS: %.1f", fps);
    bool vsync = settings_.get<bool>("vsync", true);
    if (ImGui::Checkbox("VSync", &vsync)) settings_.set("vsync", vsync);

    bool fullscreen = settings_.get<bool>("fullscreen", false);
    if (ImGui::Checkbox("Fullscreen", &fullscreen)) settings_.set("fullscreen", fullscreen);

    float animationSpeed = settings_.get<float>("animation_speed", 1.f);
    if (ImGui::SliderFloat("Animation speed", &animationSpeed, 0.1f, 3.0f)) settings_.set("animation_speed", animationSpeed);

    ImGui::InputText("Version", version_.data(), version_.size());
    if (ImGui::Button("Launch Minecraft")) {
        settings_.set("minecraft_version", std::string(version_.data()));
        core::Launcher::launchMinecraft(std::string(std::getenv("HOME") ? std::getenv("HOME") : ".") + "/.minecraft", version_.data(), serverIp_.data(), "");
    }

    ImGui::End();

    skinPreview_.draw(static_cast<float>(ImGui::GetTime() * speed));
}

} // namespace nova::ui
