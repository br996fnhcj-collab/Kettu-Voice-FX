# Kettu Voice FX Engine

Native DSP companion for the Kettu Voice FX plugin.

## Current scope

This project is deliberately separate from the JavaScript plugin:

- `VoiceFXDSP` is a small, platform-independent PCM processing core.
- The first implemented effect is Robot (ring modulation).
- Bypass is supported.
- Deep and Chipmunk are explicitly marked as not implemented yet; they are not simulated by fake controls.
- The engine does not open the microphone, record audio, transmit audio, or hook Discord by itself.

## Why this is separate

Kettu's external plugins run in its JavaScript runtime. They cannot load arbitrary Objective-C/Objective-C++ code into the iOS process. A native iOS integration would need to be built and installed as part of a compatible iOS loader/tweak build, then connected to the app's actual outgoing voice PCM path. That connection is not implemented here.

## Layout

- `Sources/VoiceFXDSP.hpp`: C++ API
- `Sources/VoiceFXDSP.cpp`: real-time-safe DSP implementation
- `Tests/VoiceFXDSPTests.cpp`: portable tests
- `.github/workflows/test-engine.yml`: compile and test on GitHub Actions

## Build and test

On macOS or Linux with a C++17 compiler:

```sh
c++ -std=c++17 -Wall -Wextra -Werror -pedantic \
  Sources/VoiceFXDSP.cpp Tests/VoiceFXDSPTests.cpp -o voicefx-tests
./voicefx-tests
```

## PCM contract

Input is mono, normalized floating-point PCM in the range [-1, 1]. The caller owns the buffer and must provide a valid sample rate. Do not allocate memory, block, log, or perform network/file I/O in the audio callback.

## Integration status

The DSP core is testable independently, but it is not yet connected to Discord/Kettu's microphone pipeline. A successful unit test does not mean that a live call is being processed.
