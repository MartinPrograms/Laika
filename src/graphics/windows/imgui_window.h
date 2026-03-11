#ifndef LAIKA_IMGUI_WINDOW_H
#define LAIKA_IMGUI_WINDOW_H
#include <string>
#include <utility>

namespace graphics::windows {
    class imgui_window {
    public:
        explicit imgui_window(std::string str) : title(std::move(str)) {

        }
        virtual ~imgui_window() = default;
        virtual void render() = 0;
    protected:
        std::string title;
    };
}

#endif //LAIKA_IMGUI_WINDOW_H