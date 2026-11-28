#pragma once

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
  #if defined(KETTU_VOICE_FX_BUILD)
    #define KETTU_VOICE_FX_API __declspec(dllexport)
  #else
    #define KETTU_VOICE_FX_API __declspec(dllimport)
  #endif
#else
  #define KETTU_VOICE_FX_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct KettuVoiceFXHandle KettuVoiceFXHandle;

typedef enum KettuVoiceFXEffect {
    KETTU_VOICE_FX_BYPASS = 0,
    KETTU_VOICE_FX_ROBOT = 1,
    KETTU_VOICE_FX_DEEP = 2,
    KETTU_VOICE_FX_CHIPMUNK = 3
} KettuVoiceFXEffect;

typedef enum KettuVoiceFXStatus {
    KETTU_VOICE_FX_OK = 0,
    KETTU_VOICE_FX_UNSUPPORTED_EFFECT = 1,
    KETTU_VOICE_FX_INVALID_BUFFER = 2,
    KETTU_VOICE_FX_INVALID_SAMPLE_RATE = 3,
    KETTU_VOICE_FX_BUFFER_TOO_LARGE = 4,
    KETTU_VOICE_FX_INVALID_HANDLE = 5
} KettuVoiceFXStatus;

typedef struct KettuVoiceFXParameters {
    KettuVoiceFXEffect effect;
    float mix;
    float robot_frequency_hz;
    float pitch_ratio;
} KettuVoiceFXParameters;

/* Create/destroy only on a control thread, never in an audio callback. */
KETTU_VOICE_FX_API KettuVoiceFXHandle* kettu_voice_fx_create(void);
KETTU_VOICE_FX_API void kettu_voice_fx_destroy(KettuVoiceFXHandle* handle);

/*
 * Configure on the same serialized audio/control queue used for process(), or
 * before starting the audio callback. Do not race configure against process().
 * No locks or allocations are performed by process().
 */
KETTU_VOICE_FX_API KettuVoiceFXStatus kettu_voice_fx_configure(
    KettuVoiceFXHandle* handle, const KettuVoiceFXParameters* parameters);

/* Mono Float32 PCM, in-place. Call from the host's outgoing-microphone PCM callback. */
KETTU_VOICE_FX_API KettuVoiceFXStatus kettu_voice_fx_process(
    KettuVoiceFXHandle* handle, float* samples, size_t frame_count, uint32_t sample_rate);

KETTU_VOICE_FX_API void kettu_voice_fx_reset(KettuVoiceFXHandle* handle);

#ifdef __cplusplus
}
#endif
