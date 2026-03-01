#include "network/WeatherService.hpp"

#include <chrono>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

namespace nova::network {

WeatherService::WeatherService(std::string apiKey) : apiKey_(std::move(apiKey)) {}
WeatherService::~WeatherService() { stop(); }

void WeatherService::start() {
    running_ = true;
    thread_ = std::jthread([this] { worker(); });
}

void WeatherService::stop() {
    running_ = false;
    if (thread_.joinable()) {
        thread_.join();
    }
}

std::string WeatherService::currentTemperature() const {
    std::scoped_lock lock(mutex_);
    return cachedTemp_;
}

void WeatherService::worker() {
    while (running_) {
        if (!apiKey_.empty()) {
            auto response = cpr::Get(cpr::Url{"https://api.openweathermap.org/data/2.5/weather"},
                                     cpr::Parameters{{"lat", "58.0105"},
                                                     {"lon", "56.2502"},
                                                     {"appid", apiKey_},
                                                     {"units", "metric"}});
            if (response.status_code == 200) {
                const auto json = nlohmann::json::parse(response.text);
                const int temp = static_cast<int>(json["main"]["temp"].get<double>());
                std::scoped_lock lock(mutex_);
                cachedTemp_ = std::to_string(temp) + "°C";
            }
        }
        for (int i = 0; i < 600 && running_; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
}

} // namespace nova::network
