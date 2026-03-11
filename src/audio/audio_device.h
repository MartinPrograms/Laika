#ifndef LAIKA_AUDIO_DEVICE_H
#define LAIKA_AUDIO_DEVICE_H

namespace audio {
    class audio_device {
    public:
        virtual ~audio_device() = default;
        virtual void init(int sample_rate, int num_channels) = 0;
        virtual void render(float* output, int sample_count, int channels) = 0;
    };
} // audio

#endif //LAIKA_AUDIO_DEVICE_H