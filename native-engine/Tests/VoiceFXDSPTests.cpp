#include "../Sources/VoiceFXDSP.hpp"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace kettu_voice_fx;

int main() {
    Processor processor;
    Parameters parameters;

    std::vector<float> untouched(128, 0.25f);
    parameters.effect = Effect::Bypass;
    if (processor.process(untouched.data(), untouched.size(), 48000, parameters) != Status::Ok) {
        return 1;
    }
    for (float value : untouched) {
        if (std::fabs(value - 0.25f) > 0.0001f) return 2;
    }

    std::vector<float> robot(480, 0.5f);
    parameters.effect = Effect::Robot;
    parameters.mix = 1.0f;
    parameters.robotFrequencyHz = 70.0f;
    if (processor.process(robot.data(), robot.size(), 48000, parameters) != Status::Ok) {
        return 3;
    }
    bool changed = false;
    for (float value : robot) {
        if (!std::isfinite(value) || value < -1.0f || value > 1.0f) return 4;
        if (std::fabs(value - 0.5f) > 0.001f) changed = true;
    }
    if (!changed) return 5;

    parameters.effect = Effect::Deep;
    if (processor.process(robot.data(), robot.size(), 48000, parameters) != Status::UnsupportedEffect) {
        return 6;
    }

    std::puts("PASS: bypass, robot processing, output bounds, unsupported-effect guard");
    return 0;
}
