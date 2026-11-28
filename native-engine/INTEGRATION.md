# Kettu integration notes

The JavaScript plugin and native DSP engine are separate deliverables.

A Kettu plugin URL can distribute JavaScript files only. It cannot cause iOS to load a C++ library or Objective-C++ source file. Native code must be included in a compatible signed iOS app/tweak build.

Before connecting this DSP core to a live call, the integration must establish all of the following:

1. A supported and stable callback for outgoing microphone PCM.
2. The exact PCM format (sample rate, channel count, sample type, and buffer lifetime).
3. A callback path that permits real-time processing without blocking.
4. A safe bypass path and restoration of the original audio when disabled.
5. A device-level test confirming that the remote call participant hears the processed output.

No private Discord symbols, undocumented selectors, or guessed function names are assumed by this project. The current engine intentionally does not hook or replace the microphone path.
