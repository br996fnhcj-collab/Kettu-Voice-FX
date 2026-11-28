#include "VoiceFXDSP.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace kettu_voice_fx {
namespace {
constexpr float kPi = 3.14159265358979323846f;
constexpr std::size_t kMaxResampleFrames = 2048;

float clampUnit(float value) noexcept {
    return std::max(-1.0f, std::min(1.0f, value));
}

void processVariableRate(float* samples,
                         std::size_t frameCount,
                         float ratio,
                         float mix) noexcept {
    std::array<float, kMaxResampleFrames> source{};
    for (std::size_t i = 0; i < frameCount; ++i) {
        source[i] = samples[i];
    }

    float position = 0.0f;
    for (std::size_t i = 0; i < frameCount; ++i) {
        const auto base = static_cast<std::size_t>(position) % frameCount;
        const auto next = (base + 1) % frameCount;
        const float fraction = position - std::floor(position);
        const float shifted = source[base] + (source[next] - source[base]) * fraction;
        samples[i] = clampUnit(samples[i] * (1.0f - mix) + shifted * mix);
        position += ratio;
        if (position >= static_cast<float>(frameCount)) {
            position -= static_cast<float>(frameCount);
        }
    }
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
    if (parameters.effect == Effect::Bypass || parameters.mix <= 0.0f || frameCount == 0) {
        return Status::Ok;
    }

    const float mix = std::max(0.0f, std::min(1.0f, parameters.mix));
    if (parameters.effect == Effect::Robot) {
        const float frequency = std::max(20.0f, std::min(500.0f, parameters.robotFrequencyHz));
        const float phaseStep = (2.0f * kPi * frequency) / static_cast<float>(sampleRate);
        for (std::size_t i = 0; i < frameCount; ++i) {
            const float carrier = std::sin(phase_);
            const float effected = samples[i] * carrier;
            samples[i] = clampUnit((samples[i] * (1.0f - mix)) + (effected * mix));
            phase_ += phaseStep;
            if (phase_ >= 2.0f * kPi) phase_ -= 2.0f * kPi;
        }
        return Status::Ok;
    }

    if (parameters.effect == Effect::Deep || parameters.effect == Effect::Chipmunk) {
        if (frameCount > kMaxResampleFrames) return Status::BufferTooLarge;
        const float deepRatio = std::max(0.5f, std::min(0.98f, parameters.pitchRatio));
        const float ratio = parameters.effect == Effect::Deep ? deepRatio : (1.0f / deepRatio);
        processVariableRate(samples, frameCount, ratio, mix);
        return Status::Ok;
    }

    return Status::UnsupportedEffect;
}

void Processor::reset() noexcept {
    phase_ = 0.0f;
}

} // namespace kettu_voice_fx
