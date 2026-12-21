#include "esc_simulator.h"

#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

void printUsage(const char* program) {
    std::cout << "Usage: " << program << " [--steps N] [COMMAND | --ticks N]...\n"
              << "With no COMMAND, reads one command per line from standard input.\n"
              << "Commands may be written with or without [ and ].\n"
              << "Example: " << program
              << " '[FORWARD 5 5 5]' --ticks 6 '[BRAKE 0 0]'\n";
}

bool parseUnsigned(const std::string& text, unsigned int& value) {
    if (text.empty() || text[0] == '-') {
        return false;
    }
    errno = 0;
    char* end = 0;
    const unsigned long parsed = std::strtoul(text.c_str(), &end, 10);
    if (errno != 0 || end != text.c_str() + text.size() ||
        parsed > std::numeric_limits<unsigned int>::max()) {
        return false;
    }
    value = static_cast<unsigned int>(parsed);
    return true;
}

std::string trim(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return std::string();
    }
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

const char* modeName(esc::MotionMode mode) {
    switch (mode) {
    case esc::MotionMode::Freewheel:
        return "FREEWHEEL";
    case esc::MotionMode::Running:
        return "RUNNING";
    case esc::MotionMode::Braking:
        return "BRAKING";
    }
    return "UNKNOWN";
}

void printState(const esc::EscSimulator& simulator) {
    const esc::MotorOutput& output = simulator.output();
    std::cout << "state=" << modeName(simulator.mode())
              << " duty=" << output.dutyCyclePercent << "%"
              << " completed_steps=" << simulator.completedSteps()
              << " remaining_steps=" << simulator.remainingSteps() << " phases=";
    for (int phase = 0; phase < 3; ++phase) {
        if (phase != 0) {
            std::cout << ',';
        }
        if (output.phases[phase].high && output.phases[phase].low) {
            std::cout << 'X';
        } else if (output.phases[phase].high) {
            std::cout << 'H';
        } else if (output.phases[phase].low) {
            std::cout << 'L';
        } else {
            std::cout << '-';
        }
    }
    std::cout << '\n';
}

bool executeCommand(const std::string& input, esc::EscSimulator& simulator) {
    std::string text = trim(input);
    if (text.empty()) {
        return true;
    }

    const bool hasOpening = text[0] == '[';
    const bool hasClosing = text[text.size() - 1] == ']';
    if (hasOpening != hasClosing) {
        std::cerr << "error: incomplete command frame\n";
        simulator.freewheel();
        return false;
    }
    if (hasOpening) {
        text = text.substr(1, text.size() - 2);
    }

    esc::Command command;
    const esc::ParseError error = esc::parseCommand(text.data(), text.size(), command);
    if (error != esc::ParseError::None) {
        std::cerr << "error: " << esc::parseErrorMessage(error) << ": " << input << '\n';
        simulator.freewheel();
        printState(simulator);
        return false;
    }

    simulator.applyCommand(command);
    std::cout << "accepted=" << esc::commandTypeName(command.type)
              << " acceleration=" << command.acceleration
              << " speed=" << command.speed
              << " power=" << command.power
              << " rotations=" << command.rotations << '\n';
    printState(simulator);
    return true;
}

} // namespace

int main(int argc, char** argv) {
    unsigned int steps = 60;
    std::vector<std::string> actions;

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--help" || argument == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        if (argument == "--steps" || argument == "--ticks") {
            if (index + 1 >= argc) {
                std::cerr << "error: " << argument << " requires a number\n";
                return 2;
            }
            unsigned int value = 0;
            if (!parseUnsigned(argv[++index], value) ||
                (argument == "--steps" && value == 0)) {
                std::cerr << "error: invalid value for " << argument << ": "
                          << argv[index] << '\n';
                return 2;
            }
            if (argument == "--steps") {
                steps = value;
            } else {
                actions.push_back("--ticks=" + std::to_string(value));
            }
            continue;
        }
        if (argument.size() > 2 && argument.substr(0, 2) == "--") {
            std::cerr << "error: unknown option: " << argument << '\n';
            return 2;
        }
        actions.push_back(argument);
    }

    esc::EscSimulator simulator(steps);
    std::cout << "Host simulation only; no hardware GPIO is accessed.\n";
    printState(simulator);

    bool successful = true;
    if (actions.empty()) {
        std::string line;
        while (std::getline(std::cin, line)) {
            if (!executeCommand(line, simulator)) {
                successful = false;
            }
        }
    } else {
        for (std::size_t index = 0; index < actions.size(); ++index) {
            const std::string& action = actions[index];
            const std::string tickPrefix = "--ticks=";
            if (action.compare(0, tickPrefix.size(), tickPrefix) == 0) {
                unsigned int ticks = 0;
                parseUnsigned(action.substr(tickPrefix.size()), ticks);
                for (unsigned int tick = 0; tick < ticks; ++tick) {
                    simulator.tick();
                }
                printState(simulator);
            } else if (!executeCommand(action, simulator)) {
                successful = false;
            }
        }
    }

    return successful ? 0 : 1;
}
