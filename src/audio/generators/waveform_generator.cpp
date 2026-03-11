#include "waveform_generator.h"

#include <cmath>


namespace audio::generators {
    waveform_generator::waveform_generator(waveform_type type) : sample_rate(0), type(type) {
    }

    void waveform_generator::init(int sample_rate, int num_channels) {
        this->sample_rate = static_cast<float>(sample_rate);
        phase.resize(num_channels, 0.0f);
    }

    void waveform_generator::render(float* output, int sample_count, int channels) {
        for (int i = 0; i < sample_count; i++) {
            for (int ch = 0; ch < channels; ch++) {
                float value = 0.0f;

                switch (type) {
                    case waveform_type::sine:
                        value = sinf(M_PI * 2.0f * phase[ch]);
                        break;
                    case waveform_type::square:
                        value = (phase[ch] < 0.5f) ? 1.0f : -1.0f;
                        break;
                    case waveform_type::triangle:
                        value = 4.0f * fabsf(phase[ch] - 0.5f) - 1.0f;
                        break;
                    case waveform_type::sawtooth:
                        value = 2.0f * (phase[ch] - floorf(phase[ch] + 0.5f));
                        break;
                }

                output[i * channels + ch] += value;

                float phaseIncrement = frequency / sample_rate;
                phase[ch] += phaseIncrement;
                if (phase[ch] >= 1.0f) {
                    phase[ch] -= 1.0f;
                }
            }
        }
    }
} // generators
// audio