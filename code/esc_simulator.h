#ifndef REALISTIC_HUMANOID_ROBOTS_ESC_SIMULATOR_H
#define REALISTIC_HUMANOID_ROBOTS_ESC_SIMULATOR_H

#include "esc_protocol.h"

#include <cstddef>
#include <cstdint>

namespace esc {

enum class MotionMode {
    Freewheel,
    Running,
    Braking
};

struct PhaseOutput {
    bool high;
    bool low;
};

struct MotorOutput {
    PhaseOutput phases[3];
    unsigned int dutyCyclePercent;

    bool anyGateEnabled() const;
};

// Host-side model of the requested commutation behavior. This class does not
// access MCU registers or physical GPIO and must not be treated as motor-ready
// firmware. In particular, real hardware still needs rotor feedback, current
// limiting, shoot-through protection, and an independent emergency stop.
class EscSimulator {
public:
    explicit EscSimulator(unsigned int stepsPerMechanicalRotation = 60);

    // Applies a validated command. Invalid commands freewheel all gates and
    // return false. Zero power/speed requests never enable a gate while running.
    bool applyCommand(const Command& command);
    void freewheel();

    // Advances one commutation step when running. Returns true if a step was
    // taken. Nudges automatically return to freewheel after their final step.
    bool tick();

    FrameParser::Status pushByte(char byte);
    ParseError lastParseError() const { return frameParser_.error(); }

    MotionMode mode() const { return mode_; }
    const Command& command() const { return command_; }
    const MotorOutput& output() const { return output_; }
    std::uint64_t completedSteps() const { return completedSteps_; }
    std::uint64_t remainingSteps() const { return remainingSteps_; }
    unsigned int stepsPerMechanicalRotation() const {
        return stepsPerMechanicalRotation_;
    }

    static bool outputsAreSafe(const MotorOutput& output);

private:
    void setRunning(const Command& command, bool forward, bool nudge);
    void updateRunningOutput();
    void clearGates();

    FrameParser frameParser_;
    Command command_;
    MotionMode mode_;
    MotorOutput output_;
    int commutationStep_;
    bool forward_;
    bool nudge_;
    unsigned int stepsPerMechanicalRotation_;
    std::uint64_t remainingSteps_;
    std::uint64_t completedSteps_;
};

} // namespace esc

#endif
