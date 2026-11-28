# Native host bridge specification

Status: proposal only. This is not an implementation of a Kettu or Discord hook.

## Goal

Allow a host application that explicitly supports audio extensions to pass outgoing microphone PCM through the Voice FX processor and expose a small settings API to its plugin UI.

## Required host guarantees

The host must provide an officially supported extension point with these properties:

- It receives outgoing microphone audio before encoding/transmission.
- The callback format is documented: sample rate, mono/stereo layout, float or integer sample format, frame count, and buffer lifetime.
- The callback runs on a real-time audio thread. The processor must not allocate, block, log, perform file/network I/O, or access UI state there.
- The host owns microphone permission, audio-session configuration, call lifecycle, and final transmission.
- The extension can be disabled immediately and must return unmodified input when bypassed.
- The host documents ABI/version compatibility and provides a supported way to load the native module.

If any guarantee is missing, the extension must remain disabled rather than guessing at private APIs.

## Proposed C ABI

The following is a host-neutral interface proposal. It does not imply that Kettu currently exports these symbols.

```c
#include <stddef.h>
#include <stdint.h>

typedef enum {
    KETTU_VFX_BYPASS = 0,
    KETTU_VFX_ROBOT = 1,
    KETTU_VFX_DEEP_EXPERIMENTAL = 2,
    KETTU_VFX_CHIPMUNK_EXPERIMENTAL = 3
} kettu_vfx_mode;

typedef struct {
    uint32_t struct_size;
    uint32_t abi_version;
    kettu_vfx_mode mode;
    float mix;
    float robot_frequency_hz;
    float pitch_ratio;
} kettu_vfx_parameters;

typedef struct kettu_vfx_processor kettu_vfx_processor;

uint32_t kettu_vfx_abi_version(void);
kettu_vfx_processor *kettu_vfx_create(void);
void kettu_vfx_destroy(kettu_vfx_processor *processor);
int32_t kettu_vfx_set_parameters(
    kettu_vfx_processor *processor,
    const kettu_vfx_parameters *parameters);
int32_t kettu_vfx_process_mono_f32(
    kettu_vfx_processor *processor,
    float *samples,
    size_t frame_count,
    uint32_t sample_rate);
void kettu_vfx_reset(kettu_vfx_processor *processor);
```

This ABI is a design sketch. A real host integration must agree on ownership, thread-safety, lifetime, error codes, and binary packaging before implementation.

## Threading and parameter updates

- Create and destroy processors only on a non-real-time thread.
- The host must serialize configuration updates or pass an immutable parameter snapshot to each audio callback.
- The audio callback must never read mutable UI objects.
- No allocation or lock acquisition is permitted in the callback.
- Bypass must preserve the original samples exactly.
- On callback format changes, the host must stop processing, reconfigure off-thread, then resume.

## Audio format and channels

The current C++ processor operates on mono Float32 PCM. Stereo support requires a defined channel policy and tests. The host must not silently reinterpret interleaved stereo as mono. Conversion, if required, must be explicit and performed within the host's real-time constraints.

## DSP maturity

- Robot is a simple ring-modulation effect.
- Deep and Chipmunk are experimental block resampling. They change pitch and playback rate together and may introduce block-boundary artifacts. They are not studio-quality pitch shifting.
- The pitch effects have a bounded scratch buffer and reject oversized blocks.
- These effects require listening tests and objective audio tests before any production use.

## Acceptance tests for a real host

1. ABI version mismatch fails closed.
2. Bypass output is bit-identical to input.
3. Invalid sample rates, null buffers, and oversized blocks return errors without crashing.
4. All output samples remain finite and within the supported PCM range.
5. Callback timing stays within the host's audio deadline on supported devices.
6. Disabling the effect restores the original microphone path immediately.
7. A consenting test-call receiver confirms the processed sound is actually transmitted.
8. No audio is recorded, stored, or sent to third parties by this module.

## Current status

The repository contains a standalone DSP prototype and a JavaScript settings/status plugin. It does not contain a Kettu native bridge, a Discord audio hook, an installable iOS package, or a signed app build. A maintainer-supported host extension point is required to proceed with live-call integration.
