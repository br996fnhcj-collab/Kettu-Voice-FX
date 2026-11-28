#include "VoiceFXDSP.hpp"

#include <algorithm>
#include <cmath>

namespace kettu_voice_fx {
namespace {
constexpr float kPi = 3.14159265358979323846f;

float clampUnit(float value) noexcept {
    return std::max(-1.0f, std::min(1.0f, value));
}
} // namespace

Status Processor::process(float* samples,
                          std::size_t frameCount,
                          std::uint32_t sampleRate,
                          const Parameters& parameters) noexcept {
    if (frameCount > 0 && samples == nullptr) {
        return Status::InvalidBuffer;
    }
    if (sampleRate == 0) {
        return Status::InvalidSampleRate;
    }

    if (parameters.effect == Effect::Bypass || parameters.mix <= 0.0f) {
        return Status::Ok;
    }

    if (parameters.effect != Effect::Robot) {
        return Status::UnsupportedEffect;
    }

    const float mix = std::max(0.0f, std::min(1.0f, parameters.mix));
    const float frequency = std::max(20.0f, std::min(500.0f, parameters.robotFrequencyHz));
    const float phaseStep = (2.0f * kPi * frequency) / static_cast<float>(sampleRate);

    for (std::size_t i = 0; i < frameCount; ++i) {
        const float carrier = std::sin(phase_);
        const float effected = samples[i] * carrier;
        samples[i] = clampUnit((samples[i] * (1.0f - mix)) + (effected * mix));

        phase_ += phaseStep;
        if (phase_ >= 2.0f * kPi) {
            phase_ -= 2.0f * kPi;
        }
    }

    return Status::Ok;
}

void Processor::reset() noexcept {
    phase_ = 0.0f;
}

} // namespace kettu_voice_fx
