# iOS host integration contract

This repository now exposes the DSP through a small C ABI suitable for a native
Objective-C++ / Swift host target. It is **not** an iOS microphone extension by
itself and does not install a microphone tap or alter Discord/Kettu audio.

## Required host-side insertion point

The host must own the outgoing microphone capture path and provide writable,
mono Float32 PCM frames immediately before its encoder / WebRTC audio-send stage.
The host callback should:

1. Keep one `KettuVoiceFXHandle` alive for the lifetime of the audio stream.
2. Create and destroy the handle on a non-real-time control thread.
3. Configure the effect before starting capture, or serialize configuration with
   the audio callback on the same queue.
4. Call `kettu_voice_fx_process(handle, pcm, frames, sampleRate)` on each
   outgoing mono PCM block.
5. Pass the processed samples to the existing encoder without changing its
   timing, frame count, or ownership rules.
6. Call reset when the stream is restarted; destroy the handle after callbacks
   have stopped.

Do not allocate, log, wait, lock, perform file/network I/O, or call UI code from
the host's real-time audio callback. The exported process function itself does
not allocate or lock. Configuration must not race processing; the host must
serialize those operations.

## Current limitations

- Input is mono Float32 PCM. Stereo hosts must downmix or process channels with
  a separately owned processor per channel outside this API.
- Robot is a ring-modulation effect.
- Deep and Chipmunk are experimental block-resampling effects. They alter speed
  as well as pitch and are not formant-preserving pitch shifters.
- The current resampling implementation accepts blocks up to 2048 frames.
- This C ABI does not discover, hook, or bypass any private iOS APIs.
- Kettu must explicitly expose or integrate the outgoing PCM callback for this
  library to affect Discord voice. A JavaScript plugin cannot create that
  missing native insertion point.

## Build and test

From this directory:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The tests exercise the C ABI and DSP with synthetic buffers; they do not prove
integration with a live microphone, Kettu, Discord, or WebRTC.
