#include "esc_protocol.h"

#include "test_harness.h"

#include <cstring>
#include <string>

namespace {

esc::ParseError parse(const std::string& text, esc::Command& command) {
    return esc::parseCommand(text.data(), text.size(), command);
}

void writeByte(esc::BitRingBuffer& buffer, unsigned int byte) {
    for (int bit = 7; bit >= 0; --bit) {
        CHECK(buffer.write(((byte >> bit) & 1u) != 0));
    }
}

void testValidCommands() {
    esc::Command command;
    CHECK(parse("FORWARD 0 0 0", command) == esc::ParseError::None);
    CHECK(command.type == esc::CommandType::Forward);
    CHECK(command.acceleration == 0 && command.speed == 0 && command.power == 0);

    CHECK(parse("reverse 10 9 8", command) == esc::ParseError::None);
    CHECK(command.type == esc::CommandType::Reverse);
    CHECK(command.acceleration == 10 && command.speed == 9 && command.power == 8);

    CHECK(parse("  Brake\t0 10  ", command) == esc::ParseError::None);
    CHECK(command.type == esc::CommandType::Brake);
    CHECK(command.acceleration == 0 && command.power == 10);

    CHECK(parse("Forward Nudge 1 2 3", command) == esc::ParseError::None);
    CHECK(command.type == esc::CommandType::ForwardNudge);
    CHECK(command.speed == 1 && command.power == 2 && command.rotations == 3);

    CHECK(parse("BACKWARD NUDGE 10 10 100", command) == esc::ParseError::None);
    CHECK(command.type == esc::CommandType::BackwardNudge);
    CHECK(command.rotations == 100);
    CHECK(esc::isValidCommand(command));
}

void testInvalidCommandsDoNotModifyOutput() {
    esc::Command command;
    CHECK(parse("FORWARD 1 2 3", command) == esc::ParseError::None);
    const esc::Command original = command;

    const char* invalid[] = {
        "", "   ", "UNKNOWN 1 2 3", "FORWARD 1 2", "FORWARD 1 2 3 4",
        "FORWARD -1 2 3", "FORWARD 1 2 11", "FORWARD 1 2 1.5",
        "FORWARD 999999999999999999999999 2 3", "REVERSE NUDGE 1 2 3",
        "BACKWARD 1 2 3", "BACKWARD NUDGE 1 2 101", "BRAKE 1",
        "BRAKE 1 2 3", "BRAKE 1 -2"
    };

    for (std::size_t index = 0; index < sizeof(invalid) / sizeof(invalid[0]); ++index) {
        CHECK(parse(invalid[index], command) != esc::ParseError::None);
        CHECK(command.type == original.type);
        CHECK(command.acceleration == original.acceleration);
        CHECK(command.speed == original.speed);
        CHECK(command.power == original.power);
        CHECK(command.rotations == original.rotations);
    }

    const std::string tooLong(33, 'A');
    CHECK(parse(tooLong, command) == esc::ParseError::TooLong);
    CHECK(esc::parseCommand(0, 0, command) == esc::ParseError::Empty);
}

void testFrameParser() {
    esc::FrameParser parser;
    esc::Command command;
    const std::string frame = "noise[FORWARD 5 6 7]trailing";
    esc::FrameParser::Status status = esc::FrameParser::Status::Incomplete;
    for (std::size_t index = 0; index < frame.size(); ++index) {
        status = parser.push(frame[index], command);
    }
    CHECK(status == esc::FrameParser::Status::Incomplete);
    CHECK(command.type == esc::CommandType::Forward);
    CHECK(command.acceleration == 5 && command.speed == 6 && command.power == 7);

    command = esc::Command();
    CHECK(parser.push('[', command) == esc::FrameParser::Status::Incomplete);
    CHECK(parser.push(']', command) == esc::FrameParser::Status::Invalid);
    CHECK(parser.error() == esc::ParseError::Empty);
    CHECK(command.type == esc::CommandType::Brake);

    // A new opening bracket resynchronizes after an unterminated frame.
    const std::string resynchronized = "[BAD[FORWARD 1 2 3]";
    status = esc::FrameParser::Status::Incomplete;
    for (std::size_t index = 0; index < resynchronized.size(); ++index) {
        status = parser.push(resynchronized[index], command);
    }
    CHECK(status == esc::FrameParser::Status::Ready);
    CHECK(command.type == esc::CommandType::Forward);

    // Oversized frames are discarded through their closing bracket.
    const std::string oversized = "[" + std::string(80, 'X') + "]";
    status = esc::FrameParser::Status::Incomplete;
    for (std::size_t index = 0; index < oversized.size(); ++index) {
        status = parser.push(oversized[index], command);
    }
    CHECK(status == esc::FrameParser::Status::Invalid);
    CHECK(parser.error() == esc::ParseError::TooLong);

    const std::string next = "[BRAKE 0 0]";
    for (std::size_t index = 0; index < next.size(); ++index) {
        status = parser.push(next[index], command);
    }
    CHECK(status == esc::FrameParser::Status::Ready);
    CHECK(command.type == esc::CommandType::Brake);
}

void testBitRingBuffer() {
    esc::BitRingBuffer buffer;
    char byte = 0;
    for (int bit = 7; bit >= 1; --bit) {
        CHECK(buffer.write(((0xa5u >> bit) & 1u) != 0));
    }
    CHECK(!buffer.readByte(byte));
    CHECK(buffer.size() == 7);
    CHECK(buffer.write((0xa5u & 1u) != 0));
    CHECK(buffer.readByte(byte));
    CHECK(static_cast<unsigned char>(byte) == 0xa5u);
    CHECK(buffer.size() == 0);

    // Fill and drain most of the queue, then refill it to exercise wraparound.
    for (unsigned int value = 0; value < 32; ++value) {
        writeByte(buffer, value);
    }
    for (unsigned int value = 0; value < 31; ++value) {
        CHECK(buffer.readByte(byte));
        CHECK(static_cast<unsigned char>(byte) == value);
    }
    for (unsigned int value = 100; value < 131; ++value) {
        writeByte(buffer, value);
    }
    CHECK(buffer.size() == esc::kBitBufferCapacity);
    CHECK(!buffer.write(true));
    CHECK(buffer.overflowed());
    CHECK(buffer.size() == esc::kBitBufferCapacity);

    CHECK(buffer.readByte(byte));
    CHECK(static_cast<unsigned char>(byte) == 31);
    for (unsigned int value = 100; value < 131; ++value) {
        CHECK(buffer.readByte(byte));
        CHECK(static_cast<unsigned char>(byte) == value);
    }
    CHECK(buffer.size() == 0);
    buffer.clearOverflow();
    CHECK(!buffer.overflowed());
}

void testBitsToFrame() {
    esc::BitRingBuffer bits;
    esc::FrameParser parser;
    esc::Command command;
    const std::string frame = "[REVERSE 10 10 10]";
    for (std::size_t index = 0; index < frame.size(); ++index) {
        writeByte(bits, static_cast<unsigned char>(frame[index]));
    }

    char byte = 0;
    esc::FrameParser::Status status = esc::FrameParser::Status::Incomplete;
    while (bits.readByte(byte)) {
        status = parser.push(byte, command);
    }
    CHECK(status == esc::FrameParser::Status::Ready);
    CHECK(command.type == esc::CommandType::Reverse);
    CHECK(command.acceleration == 10 && command.speed == 10 && command.power == 10);
}

} // namespace

int main() {
    testValidCommands();
    testInvalidCommandsDoNotModifyOutput();
    testFrameParser();
    testBitRingBuffer();
    testBitsToFrame();
    return test::result();
}
