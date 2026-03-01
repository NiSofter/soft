#pragma once

#include <atomic>
#include <mutex>
#include <string>
#include <thread>

namespace nova::network {

class WeatherService {
public:
    explicit WeatherService(std::string apiKey);
    ~WeatherService();

    void start();
    void stop();
    std::string currentTemperature() const;

private:
    void worker();

    std::string apiKey_;
    mutable std::mutex mutex_;
    std::string cachedTemp_ = "--°C";
    std::atomic_bool running_ = false;
    std::jthread thread_;
};

} // namespace nova::network
