#ifndef LAIKA_AUDIO_RENDERER_H
#define LAIKA_AUDIO_RENDERER_H

#include "miniaudio.h"

#include "audio_device.h"
#include <vector>
#include <memory>

namespace audio {
    class audio_renderer {
    public:
        explicit audio_renderer(int sample_rate, int num_channels);
        ~audio_renderer();

        void start();

        int sample_rate;
        int num_channels;
        float volume = 1.0f;
        void render(float* output, ma_uint32 sample_count, int channels) const;
        void add_audio_device(std::unique_ptr<audio_device> device) {
            device->init(sample_rate, num_channels);
            audio_devices.push_back(std::move(device));
        }

        std::vector<std::unique_ptr<audio_device>> audio_devices;

    private:
        ma_context context;
        ma_device device;


        void (*callback)(ma_device* device, void* output, const void* input, ma_uint32 frame_count);
    };
} // audio

#endif //LAIKA_AUDIO_RENDERER_H