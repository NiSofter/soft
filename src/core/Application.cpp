#include "core/Application.hpp"

#include <chrono>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include "core/SettingsManager.hpp"
#include "network/WeatherService.hpp"
#include "render/BackgroundRenderer.hpp"
#include "ui/MainDashboard.hpp"

namespace nova::core {

Application::Application() {
    settings_ = std::make_unique<SettingsManager>("settings.json");
    settings_->load();
    weather_ = std::make_unique<network::WeatherService>(settings_->get<std::string>("owm_api_key", ""));
    weather_->start();
}

Application::~Application() {
    settings_->save();
    weather_->stop();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if (window_) glfwDestroyWindow(window_);
    glfwTerminate();
}

bool Application::initWindow() {
    if (!glfwInit()) return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window_ = glfwCreateWindow(1280, 720, "Nova Launcher", nullptr, nullptr);
    if (!window_) return false;
    glfwMakeContextCurrent(window_);
    if (!gladLoadGL(glfwGetProcAddress)) return false;
    glfwSwapInterval(settings_->get<bool>("vsync", true) ? 1 : 0);
    return true;
}

void Application::initImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& style = ImGui::GetStyle();
    style.WindowRounding = 14.0f;
    style.FrameRounding = 10.0f;
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.10f, 0.13f, 0.95f);
    ImGui_ImplGlfw_InitForOpenGL(window_, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

int Application::run() {
    if (!initWindow()) return -1;
    initImGui();

    background_ = std::make_unique<render::BackgroundRenderer>();
    background_->initialize();
    dashboard_ = std::make_unique<ui::MainDashboard>(*settings_, *weather_);

    auto last = std::chrono::steady_clock::now();
    while (!glfwWindowShouldClose(window_)) {
        const auto now = std::chrono::steady_clock::now();
        const float dt = std::chrono::duration<float>(now - last).count();
        last = now;

        glfwPollEvents();
        int w = 0; int h = 0;
        glfwGetFramebufferSize(window_, &w, &h);
        glViewport(0, 0, w, h);
        glClear(GL_COLOR_BUFFER_BIT);

        background_->draw(static_cast<float>(glfwGetTime()), settings_->get<float>("animation_speed", 1.0f));

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        dashboard_->render(dt, 1.0f / std::max(dt, 0.0001f));
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window_);
    }

    return 0;
}

} // namespace nova::core
