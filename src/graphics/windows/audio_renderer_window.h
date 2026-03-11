#ifndef LAIKA_AUDIO_RENDERER_WINDOW_H
#define LAIKA_AUDIO_RENDERER_WINDOW_H
#include "imgui_window.h"
#include "../../audio/audio_renderer.h"

namespace graphics::windows {
    class audio_renderer_window : public imgui_window {
    public:
        explicit audio_renderer_window(audio::audio_renderer** renderer)
            : imgui_window("Audio Renderer"), renderer(renderer) {
        }

        void render() override;
    private:
        void ShowCreateWindow();
        audio::audio_renderer** renderer = nullptr;
    };
}

#endif //LAIKA_AUDIO_RENDERER_WINDOW_H