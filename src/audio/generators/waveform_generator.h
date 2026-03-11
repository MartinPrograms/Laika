#ifndef LAIKA_WAVEFORM_GENERATOR_H
#define LAIKA_WAVEFORM_GENERATOR_H
#include <vector>

#include "../audio_device.h"

namespace audio::generators {
    class waveform_generator : public audio_device {
    public:
        enum class waveform_type {
            sine,
            square,
            triangle,
            sawtooth
        };

        explicit waveform_generator(waveform_type type);
        void init(int sample_rate, int num_channels) override;
        void render(float* output, int sample_count, int channels) override;

        float frequency = 440.0f; // A4
    private:
        float sample_rate;
        waveform_type type;
        std::vector<float> phase; // one phase per channel
    };
}

#endif //LAIKA_WAVEFORM_GENERATOR_H
