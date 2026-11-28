# Kettu Voice FX

Project for investigating live voice effects in Kettu on iOS.

## Honest status

- The external Kettu plugin is built and published. It is a status/compatibility screen only; it does not change microphone audio.
- The portable C++17 DSP prototype implements Bypass and Robot (ring modulation), plus experimental Deep and Chipmunk block-resampling modes.
- The C++ core and its test program compile and pass locally with strict compiler warnings enabled. GitHub Actions has also passed earlier revisions; the latest commit still needs a fresh CI run.
- Deep and Chipmunk are experimental: they change pitch and playback speed together and may produce artifacts. They are not production-quality pitch shifters.
- The separate Swift package is an experimental PCM prototype, not connected to Kettu.
- There is no installable native iOS package and no verified live microphone integration.

## Install the current Kettu plugin

Paste this folder URL into Kettu > Settings > Plugins > +:

    https://raw.githubusercontent.com/br996fnhcj-collab/Kettu-Voice-FX/dist/kettu-voice-fx/

It confirms that Kettu can load the plugin. It does not activate voice effects.

## Why live effects are not available yet

Kettu's external plugin runtime is JavaScript. The public native modules exposed by the Kettu source inspected for this project cover app/device information, storage, files, themes, and bundle updates; no supported microphone PCM processing API is exposed there.

A real live changer therefore needs a native iOS component integrated into a supported KettuTweak/app build, plus a verified outgoing-audio callback for the exact Discord/Kettu version. A standalone plugin URL cannot install or load Swift/C++ code into the app.

## DSP core

- `native-engine/Sources/VoiceFXDSP.hpp` and `.cpp`: portable C++17 PCM processor.
- `native-engine/Tests/VoiceFXDSPTests.cpp`: tests for bypass, Robot, experimental Deep/Chipmunk output, output bounds, and oversized-block rejection.
- `.github/workflows/test-engine.yml`: CI compile/test workflow.

Run the core tests with:

    c++ -std=c++17 -Wall -Wextra -Werror -pedantic native-engine/Sources/VoiceFXDSP.cpp native-engine/Tests/VoiceFXDSPTests.cpp -o voicefx-tests
    ./voicefx-tests

## Native integration proposal

See [NATIVE_HOST_BRIDGE_SPEC.md](NATIVE_HOST_BRIDGE_SPEC.md) for a host-neutral native audio bridge proposal, including real-time threading rules, a draft C ABI, and acceptance tests.

The remaining blocker is a supported native audio extension point in Kettu. This project deliberately does not guess private Discord symbols or hook undocumented selectors.
