#ifndef LAIKA_WINDOW_H
#define LAIKA_WINDOW_H

#include <string>
#include <functional>

#include "SDL3/SDL.h"
#include "imgui.h"

namespace graphics {
    class window {
    public:
        explicit window(const std::string &str);
        void add_event_handler(const std::function<void()> &handler);
        void run(); // blocking
    private:
        std::vector<std::function<void()>> event_handlers;
        SDL_Window *sdl_window;
        SDL_Renderer *sdl_renderer;
    };
} // graphics

#endif //LAIKA_WINDOW_H