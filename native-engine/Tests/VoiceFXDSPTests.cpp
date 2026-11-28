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

int main() {
    Processor processor;
    Parameters parameters;

    std::vector<float> untouched(128, 0.25f);
    parameters.effect = Effect::Bypass;
    if (processor.process(untouched.data(), untouched.size(), 48000, parameters) != Status::Ok) return 1;
    for (float value : untouched) if (std::fabs(value - 0.25f) > 0.0001f) return 2;

    std::vector<float> robot(480, 0.5f);
    parameters.effect = Effect::Robot;
    parameters.mix = 1.0f;
    parameters.robotFrequencyHz = 70.0f;
    if (processor.process(robot.data(), robot.size(), 48000, parameters) != Status::Ok) return 3;
    if (!validOutput(robot)) return 4;
    bool robotChanged = false;
    for (float value : robot) if (std::fabs(value - 0.5f) > 0.001f) robotChanged = true;
    if (!robotChanged) return 5;

    std::vector<float> deep(480);
    std::vector<float> chipmunk(480);
    for (std::size_t i = 0; i < deep.size(); ++i) {
        const float sample = std::sin(2.0f * 3.14159265f * 440.0f * static_cast<float>(i) / 48000.0f);
        deep[i] = sample;
        chipmunk[i] = sample;
    }
    parameters.effect = Effect::Deep;
    if (processor.process(deep.data(), deep.size(), 48000, parameters) != Status::Ok) return 6;
    parameters.effect = Effect::Chipmunk;
    if (processor.process(chipmunk.data(), chipmunk.size(), 48000, parameters) != Status::Ok) return 7;
    if (!validOutput(deep) || !validOutput(chipmunk)) return 8;
    bool deepChanged = false, chipmunkChanged = false;
    for (std::size_t i = 0; i < deep.size(); ++i) {
        if (std::fabs(deep[i]) > 0.0001f) deepChanged = true;
        if (std::fabs(chipmunk[i]) > 0.0001f) chipmunkChanged = true;
    }
    if (!deepChanged || !chipmunkChanged) return 9;

    std::vector<float> tooLarge(2049, 0.1f);
    if (processor.process(tooLarge.data(), tooLarge.size(), 48000, parameters) != Status::BufferTooLarge) return 10;

    std::puts("PASS: bypass, robot, experimental deep/chipmunk, output bounds, buffer guard");
    return 0;
}
