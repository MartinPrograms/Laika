#include "audio_renderer.h"
#include <cmath>

void audio_callback(ma_device* device, void* output, const void* input, ma_uint32 frame_count) {
    float* out = (float*)output;
    audio::audio_renderer* renderer = (audio::audio_renderer*)device->pUserData;
    renderer->render(out, frame_count, device->playback.channels);
}

namespace audio {
    audio_renderer::audio_renderer(int sample_rate, int num_channels) : sample_rate(sample_rate), num_channels(num_channels) {
        ma_context_config context_config = ma_context_config_init();
        ma_context_init(NULL, 0, &context_config, &context);

        ma_device_config config = ma_device_config_init(ma_device_type_playback);
        config.playback.format = ma_format_f32;
        config.playback.channels = num_channels;
        config.sampleRate = sample_rate;
        config.dataCallback = audio_callback;
        config.pUserData = this;
        ma_device_init(&context, &config, &device);
    }

    audio_renderer::~audio_renderer() {
        ma_device_uninit(&device);
        ma_context_uninit(&context);
    }

    void audio_renderer::start() {
        ma_device_start(&device);

        for (const auto& device : audio_devices) {
            device->init(sample_rate, num_channels);
        }
    }

    void audio_renderer::render(float* output, ma_uint32 sample_count, int channels) const {
        // Clear output buffer
        for (ma_uint32 i = 0; i < sample_count * channels; i++) {
            output[i] = 0.0f;
        }

        // Render audio from devices
        for (const auto& device : audio_devices) {
            device->render(output, static_cast<int>(sample_count), channels);
        }

        // Apply volume
        for (ma_uint32 i = 0; i < sample_count * channels; i++) {
            output[i] *= volume;
        }
    }
} // audio