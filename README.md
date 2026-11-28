# Kettu Voice FX Engine

Native PCM-processing prototype for the Kettu Voice FX project.

## Current status

- Swift Package source and XCTest coverage are now committed.
- Robot mode uses ring modulation.
- Deep and Chipmunk are experimental variable-rate resampling modes; pitch and timing change together.
- This is a DSP library, not a Kettu plugin and not a live Discord microphone changer.

## Important limitation

Kettu external plugins run JavaScript/TypeScript. A plugin URL cannot load arbitrary Swift code into the iOS app. Live microphone processing requires a separately built native iOS integration and a verified connection to the audio path used by the exact installed Kettu/Discord version.

## Build and test

Requires Swift 5.9 or newer:

    swift test

## Files

- `Package.swift` — Swift package definition.
- `Sources/KettuVoiceFX/VoiceFXEngine.swift` — PCM processor.
- `Tests/KettuVoiceFXTests/VoiceFXEngineTests.swift` — unit tests.
- `.github/workflows/swift-tests.yml` — macOS CI test workflow.
- `INTEGRATION.md` — remaining native integration requirements.

## API example

    let engine = VoiceFXEngine(sampleRate: 48_000, channels: 1)
    engine.mode = .robot
    engine.process(&pcm)

The caller must provide PCM buffers. Microphone capture, audio routing, Discord integration, signing, and installation are not included.