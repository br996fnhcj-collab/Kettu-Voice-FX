#include "VoiceFXC.h"
#include "VoiceFXDSP.hpp"

#include <new>

struct KettuVoiceFXHandle {
    kettu_voice_fx::Processor processor;
    kettu_voice_fx::Parameters parameters;
};

namespace {
KettuVoiceFXStatus convertStatus(kettu_voice_fx::Status status) noexcept {
    return static_cast<KettuVoiceFXStatus>(status);
}
}

extern "C" KettuVoiceFXHandle* kettu_voice_fx_create(void) {
    return new (std::nothrow) KettuVoiceFXHandle{};
}

extern "C" void kettu_voice_fx_destroy(KettuVoiceFXHandle* handle) {
    delete handle;
}

extern "C" KettuVoiceFXStatus kettu_voice_fx_configure(
    KettuVoiceFXHandle* handle, const KettuVoiceFXParameters* parameters) {
    if (handle == nullptr || parameters == nullptr) return KETTU_VOICE_FX_INVALID_HANDLE;
    handle->parameters.effect = static_cast<kettu_voice_fx::Effect>(parameters->effect);
    handle->parameters.mix = parameters->mix;
    handle->parameters.robotFrequencyHz = parameters->robot_frequency_hz;
    handle->parameters.pitchRatio = parameters->pitch_ratio;
    return KETTU_VOICE_FX_OK;
}

extern "C" KettuVoiceFXStatus kettu_voice_fx_process(
    KettuVoiceFXHandle* handle, float* samples, size_t frame_count, uint32_t sample_rate) {
    if (handle == nullptr) return KETTU_VOICE_FX_INVALID_HANDLE;
    return convertStatus(handle->processor.process(
        samples, frame_count, sample_rate, handle->parameters));
}

extern "C" void kettu_voice_fx_reset(KettuVoiceFXHandle* handle) {
    if (handle != nullptr) handle->processor.reset();
}
