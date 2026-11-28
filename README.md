# Kettu Voice FX

Project for investigating live voice effects in Kettu on iOS.

## Honest status

- The external Kettu plugin is built and published. It is a status/compatibility screen only; it does not change microphone audio.
- The C++ DSP core implements Bypass and Robot (ring modulation). Its compile and unit-test workflow has passed on GitHub Actions.
- Deep and Chipmunk are not implemented in the C++ real-time core.
- The separate Swift package is an experimental PCM prototype, not connected to Kettu and not suitable as a real-time audio callback implementation in its current form.
- There is no installable native iOS package and no verified live microphone integration.

## Install the current Kettu plugin

Paste this folder URL into Kettu > Settings > Plugins > +:

    https://raw.githubusercontent.com/br996fnhcj-collab/Kettu-Voice-FX/dist/kettu-voice-fx/

It confirms that Kettu can load the plugin. It does not activate voice effects.

## Why live effects are not available yet

Kettu's external plugin runtime is JavaScript. The public native modules exposed by the Kettu source inspected for this project cover app/device information, storage, files, themes, and bundle updates; no supported microphone PCM processing API is exposed there.

A real live changer therefore needs a native iOS component integrated into a supported KettuTweak/app build, plus a verified outgoing-audio callback for the exact Discord/Kettu version. A standalone plugin URL cannot install or load Swift/C++ code into the app.

## DSP core

- `native-engine/Sources/VoiceFXDSP.hpp` and `.cpp`: portable C++17 PCM processor. Robot and bypass are implemented.
- `native-engine/Tests/VoiceFXDSPTests.cpp`: portable tests.
- `.github/workflows/test-engine.yml`: successful macOS/Linux-independent C++ CI compile/test workflow.

Run the core tests with:

    c++ -std=c++17 -Wall -Wextra -Werror -pedantic native-engine/Sources/VoiceFXDSP.cpp native-engine/Tests/VoiceFXDSPTests.cpp -o voicefx-tests
    ./voicefx-tests

## Integration plan

See `native-engine/INTEGRATION.md`. The missing work is a supported native bridge and end-to-end audio-path integration, not another JavaScript settings screen.