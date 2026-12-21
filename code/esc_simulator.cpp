#include "esc_simulator.h"

#include <stdexcept>

namespace esc {

bool MotorOutput::anyGateEnabled() const {
    for (int phase = 0; phase < 3; ++phase) {
        if (phases[phase].high || phases[phase].low) {
            return true;
        }
    }
    return false;
}

EscSimulator::EscSimulator(unsigned int stepsPerMechanicalRotation)
    : mode_(MotionMode::Freewheel), commutationStep_(0), forward_(true),
      nudge_(false), stepsPerMechanicalRotation_(stepsPerMechanicalRotation),
      remainingSteps_(0), completedSteps_(0) {
    if (stepsPerMechanicalRotation_ == 0) {
        throw std::invalid_argument("steps per mechanical rotation must be positive");
    }
    clearGates();
}

bool EscSimulator::outputsAreSafe(const MotorOutput& output) {
    for (int phase = 0; phase < 3; ++phase) {
        // Shoot-through is never valid, including during braking or transitions.
        if (output.phases[phase].high && output.phases[phase].low) {
            return false;
        }
    }
    if (output.dutyCyclePercent > 100) {
        return false;
    }
    return true;
}

void EscSimulator::clearGates() {
    for (int phase = 0; phase < 3; ++phase) {
        output_.phases[phase].high = false;
        output_.phases[phase].low = false;
    }
    output_.dutyCyclePercent = 0;
}

void EscSimulator::freewheel() {
    clearGates();
    command_ = Command();
    mode_ = MotionMode::Freewheel;
    nudge_ = false;
    remainingSteps_ = 0;
}

bool EscSimulator::applyCommand(const Command& command) {
    if (!isValidCommand(command)) {
        freewheel();
        return false;
    }

    command_ = command;
    nudge_ = false;
    remainingSteps_ = 0;

    switch (command.type) {
    case CommandType::Forward:
        setRunning(command, true, false);
        break;
    case CommandType::Reverse:
        setRunning(command, false, false);
        break;
    case CommandType::ForwardNudge:
        setRunning(command, true, true);
        break;
    case CommandType::BackwardNudge:
        setRunning(command, false, true);
        break;
    case CommandType::Brake:
        clearGates();
        if (command.power == 0) {
            // BRAKE 0 0 is the explicit freewheel/coast request.
            mode_ = MotionMode::Freewheel;
        } else {
            // Braking uses only low-side gates. No phase ever has both gates on.
            mode_ = MotionMode::Braking;
            for (int phase = 0; phase < 3; ++phase) {
                output_.phases[phase].low = true;
            }
            output_.dutyCyclePercent = static_cast<unsigned int>(command.power * 10);
        }
        break;
    }

    return true;
}

void EscSimulator::setRunning(const Command& command, bool forward, bool nudge) {
    clearGates();
    forward_ = forward;
    nudge_ = nudge;

    if (nudge) {
        remainingSteps_ = static_cast<std::uint64_t>(command.rotations) *
                          stepsPerMechanicalRotation_;
    }

    if (command.speed == 0 || command.power == 0 ||
        (nudge && remainingSteps_ == 0)) {
        mode_ = MotionMode::Freewheel;
        nudge_ = false;
        remainingSteps_ = 0;
        return;
    }

    mode_ = MotionMode::Running;
    updateRunningOutput();
}

void EscSimulator::updateRunningOutput() {
    clearGates();
    if (mode_ != MotionMode::Running) {
        return;
    }

    // Six-step commutation table: {high-side phase, low-side phase}.
    static const int phases[6][2] = {
        {0, 1}, {0, 2}, {1, 2}, {1, 0}, {2, 0}, {2, 1}
    };
    const int highPhase = phases[commutationStep_][0];
    const int lowPhase = phases[commutationStep_][1];
    output_.phases[highPhase].high = true;
    output_.phases[lowPhase].low = true;
    output_.dutyCyclePercent = static_cast<unsigned int>(command_.power * 10);
}

bool EscSimulator::tick() {
    if (mode_ != MotionMode::Running || command_.speed == 0 || command_.power == 0) {
        return false;
    }

    if (forward_) {
        commutationStep_ = (commutationStep_ + 1) % 6;
    } else {
        commutationStep_ = (commutationStep_ + 5) % 6;
    }
    ++completedSteps_;

    if (nudge_ && remainingSteps_ > 0) {
        --remainingSteps_;
        if (remainingSteps_ == 0) {
            freewheel();
            return true;
        }
    }

    updateRunningOutput();
    return outputsAreSafe(output_);
}

FrameParser::Status EscSimulator::pushByte(char byte) {
    Command parsed;
    const FrameParser::Status status = frameParser_.push(byte, parsed);
    if (status == FrameParser::Status::Ready) {
        applyCommand(parsed);
    } else if (status == FrameParser::Status::Invalid) {
        // A malformed or overflowing frame is treated as a communication fault:
        // stop driving the simulated power stage rather than keeping stale output.
        freewheel();
    }
    return status;
}

} // namespace esc
