#pragma once

#include <cstddef>
#include <cstdint>

namespace kettu_voice_fx {

enum class Effect : std::uint8_t {
    Bypass = 0,
    Robot = 1,
    Deep = 2,
    Chipmunk = 3
};

enum class Status : std::uint8_t {
    Ok = 0,
    UnsupportedEffect = 1,
    InvalidBuffer = 2,
    InvalidSampleRate = 3
};

struct Parameters {
    Effect effect = Effect::Bypass;
    float mix = 1.0f;
    float robotFrequencyHz = 70.0f;
};

class Processor final {
public:
    Processor() noexcept = default;

    // Processes mono float PCM in-place. Safe for use in a real-time callback:
    // no allocations, locks, logging, or I/O are performed.
    Status process(float* samples,
                   std::size_t frameCount,
                   std::uint32_t sampleRate,
                   const Parameters& parameters) noexcept;

    void reset() noexcept;

private:
    float phase_ = 0.0f;
};

} // namespace kettu_voice_fx
