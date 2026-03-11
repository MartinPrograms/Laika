#include "audio/audio_renderer.h"
#include "graphics/window.h"
#include "graphics/windows/audio_renderer_window.h"

int main() {
    graphics::window win("Laika - DAW");
    audio::audio_renderer* renderer = nullptr;
    graphics::windows::audio_renderer_window audio_window(&renderer);

    win.add_event_handler([&]() {
        audio_window.render();
    });

    win.run();
    return 0;
}
