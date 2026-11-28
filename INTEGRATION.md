# Live Kettu integration status

The Swift package is a reusable PCM processing prototype. It does not include microphone capture, an audio session, a Discord hook, a Kettu native bridge, or an installable iOS tweak.

Kettu external plugins execute JavaScript/TypeScript. A normal plugin URL cannot load arbitrary Swift code into the iOS app. The current JavaScript plugin can expose controls, but it cannot call this Swift package unless a compatible native bridge is added to the host.

## Remaining engineering work

1. Confirm the exact installed Kettu/KettuTweak version and inspect its supported extension points.
2. Verify the audio capture/send pipeline used by that exact Discord build rather than guessing private class names or selectors.
3. Build a native iOS component for the supported loader and device configuration.
4. Expose a narrow settings bridge between the JavaScript UI and native processor.
5. Run processing on the audio callback without allocations, blocking locks, logging, or UI work.
6. Test bypass and effects end-to-end on the target device with a consenting test call.
7. Package, sign, install, and verify the native component.

## DSP limitations

- Robot is ring modulation.
- Deep and Chipmunk are experimental variable-rate resampling. Pitch and timing change together; these are not high-quality pitch-shifting algorithms.
- No live microphone integration is implemented yet.
- No .deb, .dylib, IPA, or installable Kettu plugin is produced by this package.