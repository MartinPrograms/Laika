#ifndef LAIKA_UTILITIES_H
#define LAIKA_UTILITIES_H

#include <cmath>
#include "imgui.h"

namespace graphics::utilities {
    /// First converts the linear_value to dB, then applies the slider, and finally converts back to linear.
    inline bool SliderFloatDB(const char* label, float* linear_value, float db_min, float db_max) {
        float db_value = 20.0f * log10f(*linear_value);
        if (ImGui::SliderFloat(label, &db_value, db_min, db_max)) {
            *linear_value = powf(10.0f, db_value / 20.0f);
            return true;
        }
        return false;
    }

    /// Slider for frequency values, with a logarithmic scale. The slider will display the frequency in Hz, but the underlying value will be linear.
    inline bool SliderFrequency(const char* label, float* frequency, float freq_min, float freq_max) {
        float log_freq_min = log10f(freq_min);
        float log_freq_max = log10f(freq_max);
        float log_freq_value = log10f(*frequency);
        if (ImGui::SliderFloat(label, &log_freq_value, log_freq_min, log_freq_max)) {
            *frequency = powf(10.0f, log_freq_value);
            return true;
        }
        return false;
    }
}

#endif //LAIKA_UTILITIES_H