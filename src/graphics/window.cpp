#include "window.h"

#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"

namespace graphics {
    window::window(const std::string &str) {
        auto context = ImGui::CreateContext();
        ImGui::SetCurrentContext(context);

        sdl_window = SDL_CreateWindow(str.c_str(), 1920, 1080, SDL_WINDOW_MAXIMIZED);
        sdl_renderer = SDL_CreateRenderer(sdl_window, nullptr);
        ImGui_ImplSDL3_InitForSDLRenderer(sdl_window, sdl_renderer);
        ImGui_ImplSDLRenderer3_Init(sdl_renderer);

        // Enable docking
        ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    }

    void window::add_event_handler(const std::function<void()> &handler) {
        event_handlers.push_back(handler);
    }

    void window::run() {
        bool running = true;
        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }

                ImGui_ImplSDL3_ProcessEvent(&event);
            }

            ImGui_ImplSDL3_NewFrame();
            ImGui_ImplSDLRenderer3_NewFrame();
            ImGui::NewFrame();

            SDL_SetRenderDrawColor(sdl_renderer, 0, 0, 0, 0);
            SDL_RenderClear(sdl_renderer);

            ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

            for (auto &handler : event_handlers) {
                handler();
            }

            ImGui::Render();
            ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), sdl_renderer);

            SDL_RenderPresent(sdl_renderer);
        }
    }
} // graphics