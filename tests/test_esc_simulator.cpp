#include "esc_simulator.h"

#include "test_harness.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace {

esc::Command command(esc::CommandType type, int acceleration, int speed,
                     int power, int rotations = 0) {
    esc::Command result;
    result.type = type;
    result.acceleration = acceleration;
    result.speed = speed;
    result.power = power;
    result.rotations = rotations;
    return result;
}

std::pair<int, int> activePhases(const esc::MotorOutput& output) {
    int high = -1;
    int low = -1;
    for (int phase = 0; phase < 3; ++phase) {
        if (output.phases[phase].high) {
            high = phase;
        }
        if (output.phases[phase].low) {
            low = phase;
        }
    }
    return std::make_pair(high, low);
}

void testStartupAndContinuousMotion() {
    esc::EscSimulator simulator(6);
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
    CHECK(simulator.output().dutyCyclePercent == 0);
    CHECK(esc::EscSimulator::outputsAreSafe(simulator.output()));

    CHECK(simulator.applyCommand(command(esc::CommandType::Forward, 5, 5, 10)));
    CHECK(simulator.mode() == esc::MotionMode::Running);
    CHECK(simulator.output().dutyCyclePercent == 100);
    CHECK(activePhases(simulator.output()) == std::make_pair(0, 1));
    CHECK(esc::EscSimulator::outputsAreSafe(simulator.output()));

    CHECK(simulator.tick());
    CHECK(activePhases(simulator.output()) == std::make_pair(0, 2));
    CHECK(simulator.completedSteps() == 1);

    esc::EscSimulator reverse(6);
    CHECK(reverse.applyCommand(command(esc::CommandType::Reverse, 5, 5, 5)));
    CHECK(reverse.tick());
    CHECK(activePhases(reverse.output()) == std::make_pair(2, 1));
    CHECK(reverse.output().dutyCyclePercent == 50);
}

void testZeroOutputAndBraking() {
    esc::EscSimulator simulator(6);
    CHECK(simulator.applyCommand(command(esc::CommandType::Forward, 5, 0, 10)));
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
    CHECK(!simulator.tick());

    CHECK(simulator.applyCommand(command(esc::CommandType::Reverse, 5, 5, 0)));
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());

    CHECK(simulator.applyCommand(command(esc::CommandType::Brake, 5, 0, 5)));
    CHECK(simulator.mode() == esc::MotionMode::Braking);
    CHECK(simulator.output().dutyCyclePercent == 50);
    for (int phase = 0; phase < 3; ++phase) {
        CHECK(!simulator.output().phases[phase].high);
        CHECK(simulator.output().phases[phase].low);
    }
    CHECK(esc::EscSimulator::outputsAreSafe(simulator.output()));
    CHECK(!simulator.tick());

    CHECK(simulator.applyCommand(command(esc::CommandType::Brake, 0, 0, 0)));
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
}

void testNudgeCompletion() {
    esc::EscSimulator simulator(6);
    CHECK(simulator.applyCommand(
        command(esc::CommandType::ForwardNudge, 0, 5, 5, 2)));
    CHECK(simulator.remainingSteps() == 12);

    for (int step = 0; step < 11; ++step) {
        CHECK(simulator.tick());
        CHECK(simulator.mode() == esc::MotionMode::Running);
    }
    CHECK(simulator.remainingSteps() == 1);
    CHECK(simulator.tick());
    CHECK(simulator.remainingSteps() == 0);
    CHECK(simulator.completedSteps() == 12);
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
    CHECK(!simulator.tick());

    CHECK(simulator.applyCommand(
        command(esc::CommandType::BackwardNudge, 0, 5, 5, 0)));
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
}

void testInvalidInputFreewheels() {
    esc::EscSimulator simulator(6);
    CHECK(simulator.applyCommand(command(esc::CommandType::Forward, 5, 5, 5)));
    esc::Command invalid = command(esc::CommandType::Reverse, 5, 5, 11);
    CHECK(!simulator.applyCommand(invalid));
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());

    const std::string valid = "[FORWARD 5 5 5]";
    esc::FrameParser::Status status = esc::FrameParser::Status::Incomplete;
    for (std::size_t index = 0; index < valid.size(); ++index) {
        status = simulator.pushByte(valid[index]);
    }
    CHECK(status == esc::FrameParser::Status::Ready);
    CHECK(simulator.mode() == esc::MotionMode::Running);

    const std::string invalidFrame = "[FORWARD 5 5 999]";
    for (std::size_t index = 0; index < invalidFrame.size(); ++index) {
        status = simulator.pushByte(invalidFrame[index]);
    }
    CHECK(status == esc::FrameParser::Status::Invalid);
    CHECK(simulator.lastParseError() == esc::ParseError::OutOfRange);
    CHECK(simulator.mode() == esc::MotionMode::Freewheel);
    CHECK(!simulator.output().anyGateEnabled());
}

void testOutputInvariantAndConfiguration() {
    esc::MotorOutput output = {};
    output.phases[0].high = true;
    output.phases[0].low = true;
    CHECK(!esc::EscSimulator::outputsAreSafe(output));
    output.phases[0].low = false;
    output.dutyCyclePercent = 101;
    CHECK(!esc::EscSimulator::outputsAreSafe(output));

    bool threw = false;
    try {
        esc::EscSimulator invalid(0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    CHECK(threw);
}

} // namespace

int main() {
    testStartupAndContinuousMotion();
    testZeroOutputAndBraking();
    testNudgeCompletion();
    testInvalidInputFreewheels();
    testOutputInvariantAndConfiguration();
    return test::result();
}
