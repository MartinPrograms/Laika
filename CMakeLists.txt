cmake_minimum_required(VERSION 3.31)
project(Laika)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.92.5-docking
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
)

FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG 0.11.24
)

FetchContent_Declare(
    sdl3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.0
)

FetchContent_MakeAvailable(imgui spdlog miniaudio sdl3)

set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")
add_executable(Laika ${SOURCES} ${IMGUI_SOURCES})

target_include_directories(Laika PRIVATE ${imgui_SOURCE_DIR} ${spdlog_SOURCE_DIR} ${miniaudio_SOURCE_DIR} ${sdl3_SOURCE_DIR}/include)
target_link_libraries(Laika PRIVATE SDL3::SDL3 spdlog::spdlog miniaudio)
