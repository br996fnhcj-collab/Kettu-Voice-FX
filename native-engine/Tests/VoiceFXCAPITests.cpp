#include "../Sources/VoiceFXC.h"

#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>

int main() {
    KettuVoiceFXHandle* handle = kettu_voice_fx_create();
    assert(handle != nullptr);

    float samples[480]{};
    samples[0] = 0.5f;
    assert(kettu_voice_fx_process(handle, samples, 480, 48000) == KETTU_VOICE_FX_OK);

    KettuVoiceFXParameters parameters{
        KETTU_VOICE_FX_ROBOT, 1.0f, 80.0f, 0.82f
    };
    assert(kettu_voice_fx_configure(handle, &parameters) == KETTU_VOICE_FX_OK);
    for (std::size_t i = 0; i < 480; ++i) {
        samples[i] = 0.25f * std::sin(2.0f * 3.14159265f * 440.0f *
                                      static_cast<float>(i) / 48000.0f);
    }
    assert(kettu_voice_fx_process(handle, samples, 480, 48000) == KETTU_VOICE_FX_OK);
    bool changed = false;
    for (float sample : samples) {
        assert(std::isfinite(sample));
        assert(std::fabs(sample) <= 1.0f);
        if (std::fabs(sample) > 0.0001f) changed = true;
    }
    assert(changed);

    assert(kettu_voice_fx_process(handle, nullptr, 1, 48000) == KETTU_VOICE_FX_INVALID_BUFFER);
    assert(kettu_voice_fx_process(handle, samples, 480, 0) == KETTU_VOICE_FX_INVALID_SAMPLE_RATE);
    kettu_voice_fx_reset(handle);
    kettu_voice_fx_destroy(handle);
    assert(kettu_voice_fx_process(nullptr, samples, 480, 48000) == KETTU_VOICE_FX_INVALID_HANDLE);
    return 0;
}
