#pragma once

#include <mutex>
#include <string>

#include <nlohmann/json.hpp>

namespace nova::core {

class SettingsManager {
public:
    explicit SettingsManager(std::string path);

    void load();
    void save() const;

    template <typename T>
    T get(const std::string& key, const T& fallback) const {
        std::scoped_lock lock(mutex_);
        return settings_.value(key, fallback);
    }

    template <typename T>
    void set(const std::string& key, const T& value) {
        std::scoped_lock lock(mutex_);
        settings_[key] = value;
    }

private:
    std::string path_;
    mutable std::mutex mutex_;
    nlohmann::json settings_;
};

} // namespace nova::core
