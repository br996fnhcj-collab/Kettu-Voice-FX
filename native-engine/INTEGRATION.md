# Kettu integration notes

The JavaScript plugin and native DSP engine are separate deliverables.

A Kettu plugin URL can distribute JavaScript files only. It cannot cause iOS to load a C++ library or Objective-C++ source file. Native code must be included in a compatible signed iOS app/tweak build.

## Current DSP prototype

- Robot: ring modulation.
- Deep and Chipmunk: experimental, block-based variable-rate resampling. They alter pitch and speed together, are not formant-preserving, and can produce block-boundary artifacts. They are not production-quality live voice effects.
- The C++ core uses a fixed 2048-sample scratch buffer for these two modes and rejects larger blocks rather than allocating memory in the audio callback.

## Required host integration

Before connecting this DSP core to a live call, the integration must establish all of the following:

1. A supported and stable callback for outgoing microphone PCM.
2. The exact PCM format (sample rate, channel count, sample type, and buffer lifetime).
3. A callback path that permits real-time processing without blocking.
4. A safe bypass path and restoration of the original audio when disabled.
5. A narrow, supported bridge for effect settings from the plugin UI to native code.
6. A device-level test confirming that the remote call participant hears the processed output.

No private Discord symbols, undocumented selectors, or guessed function names are assumed by this project. The current engine intentionally does not hook or replace the microphone path. The plugin remains a settings/status screen until Kettu exposes a supported native audio extension point or the host app is modified by its maintainers.
