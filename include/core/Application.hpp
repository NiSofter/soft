#pragma once

#include <memory>

struct GLFWwindow;

namespace nova::core {
class SettingsManager;
}
namespace nova::network {
class WeatherService;
}
namespace nova::ui {
class MainDashboard;
}
namespace nova::render {
class BackgroundRenderer;
}

namespace nova::core {

class Application {
public:
    Application();
    ~Application();
    int run();

private:
    bool initWindow();
    void initImGui();

    GLFWwindow* window_ = nullptr;
    std::unique_ptr<SettingsManager> settings_;
    std::unique_ptr<network::WeatherService> weather_;
    std::unique_ptr<ui::MainDashboard> dashboard_;
    std::unique_ptr<render::BackgroundRenderer> background_;
};

} // namespace nova::core
