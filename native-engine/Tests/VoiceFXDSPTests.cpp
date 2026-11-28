#include "../Sources/VoiceFXDSP.hpp"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace kettu_voice_fx;

static bool validOutput(const std::vector<float>& values) {
    for (float value : values) {
        if (!std::isfinite(value) || value < -1.0f || value > 1.0f) return false;
    }
    return true;
}

static bool differs(const std::vector<float>& a, const std::vector<float>& b) {
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::fabs(a[i] - b[i]) > 0.0001f) return true;
    }
    return false;
}

int main() {
    Processor processor;
    Parameters parameters;

    std::vector<float> untouched(128, 0.25f);
    parameters.effect = Effect::Bypass;
    if (processor.process(untouched.data(), untouched.size(), 48000, parameters) != Status::Ok) return 1;
    for (float value : untouched) if (std::fabs(value - 0.25f) > 0.0001f) return 2;

    std::vector<float> robot(480, 0.5f);
    const auto robotInput = robot;
    parameters.effect = Effect::Robot;
    parameters.mix = 1.0f;
    parameters.robotFrequencyHz = 70.0f;
    if (processor.process(robot.data(), robot.size(), 48000, parameters) != Status::Ok) return 3;
    if (!validOutput(robot) || !differs(robot, robotInput)) return 4;

    std::vector<float> deep(480), chipmunk(480);
    for (std::size_t i = 0; i < deep.size(); ++i) {
        const float sample = std::sin(2.0f * 3.14159265f * 440.0f * static_cast<float>(i) / 48000.0f);
        deep[i] = sample;
        chipmunk[i] = sample;
    }
    const auto pitchInput = deep;
    parameters.effect = Effect::Deep;
    if (processor.process(deep.data(), deep.size(), 48000, parameters) != Status::Ok) return 5;
    parameters.effect = Effect::Chipmunk;
    if (processor.process(chipmunk.data(), chipmunk.size(), 48000, parameters) != Status::Ok) return 6;
    if (!validOutput(deep) || !validOutput(chipmunk)) return 7;
    if (!differs(deep, pitchInput) || !differs(chipmunk, pitchInput)) return 8;

    std::vector<float> tooLarge(2049, 0.1f);
    if (processor.process(tooLarge.data(), tooLarge.size(), 48000, parameters) != Status::BufferTooLarge) return 9;

    std::puts("PASS: bypass, robot, experimental deep/chipmunk, output bounds, buffer guard");
    return 0;
}
