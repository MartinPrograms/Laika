#include "audio_renderer_window.h"
#include "imgui.h"
#include "../Utilities.h"
#include "../../audio/generators/waveform_generator.h"

void graphics::windows::audio_renderer_window::render() {
    ImGui::Begin(title.c_str());
    if (*renderer != nullptr) {
        ImGui::Text("Sample Rate: %d", (*renderer)->sample_rate);
        ImGui::Text("Num Channels: %d", (*renderer)->num_channels);
        utilities::SliderFloatDB("Volume (dB)", &(*renderer)->volume, -60.0f, 0.0f);
    }

    if (*renderer == nullptr) {
        ImGui::Text("No audio renderer created yet.");

        ShowCreateWindow();
    } else {
        ImGui::Text("Audio renderer created.");

        if (ImGui::Button("Destroy")) {
            delete *renderer;
            *renderer = nullptr;
        }
    }
    ImGui::End();
}

void graphics::windows::audio_renderer_window::ShowCreateWindow() {
    static bool show_create_window = false;
    if (ImGui::Button("Create")) {
        show_create_window = true;
    }

    if (show_create_window) {
        ImGui::Begin("Create Audio Renderer", &show_create_window);
        static int sample_rate = 48000;
        static int num_channels = 2;
        ImGui::InputInt("Sample Rate", &sample_rate);
        ImGui::InputInt("Num Channels", &num_channels);

        if (ImGui::Button("Create")) {
            *renderer = new audio::audio_renderer(sample_rate, num_channels);
            show_create_window = false;
            (*renderer)->start();
        }
        ImGui::End();
    }
}
