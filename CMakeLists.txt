cmake_minimum_required(VERSION 3.20)
project(NovaLauncher VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.3.9
)
FetchContent_Declare(
  glad
  GIT_REPOSITORY https://github.com/Dav1dde/glad.git
  GIT_TAG v2.0.6
)
FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.90.8
)
FetchContent_Declare(
  json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG master
)

FetchContent_Declare(
  cpr
  GIT_REPOSITORY https://github.com/libcpr/cpr.git
  GIT_TAG 1.11.0
)

FetchContent_MakeAvailable(glfw glad imgui json lodepng cpr)

add_library(gladlib STATIC ${glad_SOURCE_DIR}/src/gl.c)
target_include_directories(gladlib PUBLIC ${glad_SOURCE_DIR}/include)

add_library(imgui_backend STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui_backend PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui_backend PUBLIC glfw)

add_executable(nova_launcher
  src/main.cpp
  src/core/Application.cpp
  src/core/SettingsManager.cpp
  src/core/Launcher.cpp
  src/ui/MainDashboard.cpp
  src/network/MinecraftPing.cpp
  src/network/WeatherService.cpp
  src/auth/MicrosoftAuth.cpp
  src/utils/SecureStorage.cpp
  src/utils/Base64.cpp
  src/render/Shader.cpp
  src/render/BackgroundRenderer.cpp
  src/render/SkinService.cpp
  src/render/SkinPreviewRenderer.cpp
)

target_include_directories(nova_launcher PRIVATE include external ${glad_SOURCE_DIR}/include)
add_library(lodepnglib STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepnglib PUBLIC ${lodepng_SOURCE_DIR})

target_link_libraries(nova_launcher PRIVATE glfw gladlib imgui_backend lodepnglib nlohmann_json::nlohmann_json cpr::cpr)

if (UNIX AND NOT APPLE)
  target_link_libraries(nova_launcher PRIVATE dl pthread)
endif()

if (WIN32)
  target_link_libraries(nova_launcher PRIVATE ws2_32)
endif()
