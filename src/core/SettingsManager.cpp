#include "core/SettingsManager.hpp"

#include <filesystem>
#include <fstream>

namespace nova::core {

SettingsManager::SettingsManager(std::string path) : path_(std::move(path)) {}

void SettingsManager::load() {
    std::scoped_lock lock(mutex_);
    if (!std::filesystem::exists(path_)) {
        settings_ = {
            {"fps_limit", 144},
            {"fullscreen", false},
            {"vsync", true},
            {"animation_speed", 1.0f},
            {"minecraft_version", "1.20.6"},
            {"remember_login", true},
            {"ui_scale", 1.0f},
            {"owm_api_key", ""},
            {"ms_client_id", ""}
        };
        return;
    }

    std::ifstream in(path_);
    in >> settings_;
}

void SettingsManager::save() const {
    std::scoped_lock lock(mutex_);
    std::ofstream out(path_);
    out << settings_.dump(2);
}

} // namespace nova::core
