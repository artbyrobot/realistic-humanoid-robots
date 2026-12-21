#include "esc_protocol.h"

#include <cctype>

namespace esc {
namespace {

struct Token {
    const char* data;
    std::size_t length;
};

bool isSpace(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n';
}

char asciiLower(char value) {
    if (value >= 'A' && value <= 'Z') {
        return static_cast<char>(value - 'A' + 'a');
    }
    return value;
}

bool tokenEquals(const Token& token, const char* expected) {
    std::size_t index = 0;
    while (index < token.length && expected[index] != '\0') {
        if (asciiLower(token.data[index]) != asciiLower(expected[index])) {
            return false;
        }
        ++index;
    }
    return index == token.length && expected[index] == '\0';
}

std::size_t tokenize(const char* text, std::size_t length, Token* tokens,
                     std::size_t capacity) {
    std::size_t position = 0;
    std::size_t count = 0;

    while (position < length) {
        while (position < length && isSpace(text[position])) {
            ++position;
        }
        if (position == length) {
            break;
        }

        const std::size_t start = position;
        while (position < length && !isSpace(text[position])) {
            ++position;
        }

        if (count < capacity) {
            tokens[count].data = text + start;
            tokens[count].length = position - start;
        }
        ++count;
    }
    return count;
}

ParseError parseNumber(const Token& token, int maximum, int& output) {
    if (token.length == 0) {
        return ParseError::InvalidFormat;
    }

    int value = 0;
    for (std::size_t index = 0; index < token.length; ++index) {
        const char digit = token.data[index];
        if (digit < '0' || digit > '9') {
            return ParseError::InvalidFormat;
        }

        const int numericDigit = digit - '0';
        if (value > (maximum - numericDigit) / 10) {
            return ParseError::OutOfRange;
        }
        value = value * 10 + numericDigit;
    }

    if (value > maximum) {
        return ParseError::OutOfRange;
    }
    output = value;
    return ParseError::None;
}

bool inRange(int value, int maximum) {
    return value >= 0 && value <= maximum;
}

} // namespace

Command::Command()
    : type(CommandType::Brake), acceleration(0), speed(0), power(0), rotations(0) {}

ParseError parseCommand(const char* text, std::size_t length, Command& output) {
    if (text == 0 || length == 0) {
        return ParseError::Empty;
    }
    if (length > kMaxCommandLength) {
        return ParseError::TooLong;
    }

    // Five tokens accommodate "BACKWARD NUDGE 10 10 100". One extra slot
    // lets us distinguish valid input from input with trailing arguments.
    Token tokens[6];
    const std::size_t count = tokenize(text, length, tokens, 6);
    if (count == 0) {
        return ParseError::Empty;
    }
    if (count > 5) {
        return ParseError::InvalidFormat;
    }

    Command parsed;
    ParseError error = ParseError::None;

    if (tokenEquals(tokens[0], "FORWARD") || tokenEquals(tokens[0], "REVERSE")) {
        const bool forward = tokenEquals(tokens[0], "FORWARD");
        if (count >= 2 && tokenEquals(tokens[1], "NUDGE")) {
            if (!forward || count != 5) {
                return ParseError::InvalidFormat;
            }
            parsed.type = CommandType::ForwardNudge;
            error = parseNumber(tokens[2], 10, parsed.speed);
            if (error == ParseError::None) {
                error = parseNumber(tokens[3], 10, parsed.power);
            }
            if (error == ParseError::None) {
                error = parseNumber(tokens[4], 100, parsed.rotations);
            }
        } else {
            if (count != 4) {
                return ParseError::InvalidFormat;
            }
            parsed.type = forward ? CommandType::Forward : CommandType::Reverse;
            error = parseNumber(tokens[1], 10, parsed.acceleration);
            if (error == ParseError::None) {
                error = parseNumber(tokens[2], 10, parsed.speed);
            }
            if (error == ParseError::None) {
                error = parseNumber(tokens[3], 10, parsed.power);
            }
        }
    } else if (tokenEquals(tokens[0], "BACKWARD")) {
        if (count < 2 || !tokenEquals(tokens[1], "NUDGE") || count != 5) {
            return count >= 2 && tokenEquals(tokens[1], "NUDGE")
                       ? ParseError::InvalidFormat
                       : ParseError::UnknownCommand;
        }
        parsed.type = CommandType::BackwardNudge;
        error = parseNumber(tokens[2], 10, parsed.speed);
        if (error == ParseError::None) {
            error = parseNumber(tokens[3], 10, parsed.power);
        }
        if (error == ParseError::None) {
            error = parseNumber(tokens[4], 100, parsed.rotations);
        }
    } else if (tokenEquals(tokens[0], "BRAKE")) {
        if (count != 3) {
            return ParseError::InvalidFormat;
        }
        parsed.type = CommandType::Brake;
        error = parseNumber(tokens[1], 10, parsed.acceleration);
        if (error == ParseError::None) {
            error = parseNumber(tokens[2], 10, parsed.power);
        }
    } else {
        return ParseError::UnknownCommand;
    }

    if (error != ParseError::None) {
        return error;
    }

    output = parsed;
    return ParseError::None;
}

bool isValidCommand(const Command& command) {
    if (!inRange(command.acceleration, 10) || !inRange(command.power, 10) ||
        !inRange(command.speed, 10) || !inRange(command.rotations, 100)) {
        return false;
    }

    switch (command.type) {
    case CommandType::Forward:
    case CommandType::Reverse:
        return command.rotations == 0;
    case CommandType::Brake:
        return command.speed == 0 && command.rotations == 0;
    case CommandType::ForwardNudge:
    case CommandType::BackwardNudge:
        return command.acceleration == 0;
    }
    return false;
}

const char* parseErrorMessage(ParseError error) {
    switch (error) {
    case ParseError::None:
        return "no error";
    case ParseError::Empty:
        return "empty command";
    case ParseError::TooLong:
        return "command exceeds 32 characters";
    case ParseError::UnknownCommand:
        return "unknown command";
    case ParseError::InvalidFormat:
        return "invalid command format";
    case ParseError::OutOfRange:
        return "numeric argument is outside its allowed range";
    }
    return "unknown parse error";
}

const char* commandTypeName(CommandType type) {
    switch (type) {
    case CommandType::Forward:
        return "FORWARD";
    case CommandType::Reverse:
        return "REVERSE";
    case CommandType::Brake:
        return "BRAKE";
    case CommandType::ForwardNudge:
        return "FORWARD NUDGE";
    case CommandType::BackwardNudge:
        return "BACKWARD NUDGE";
    }
    return "UNKNOWN";
}

FrameParser::FrameParser()
    : length_(0), inFrame_(false), discarding_(false), error_(ParseError::None) {
    buffer_[0] = '\0';
}

void FrameParser::clearFrame() {
    length_ = 0;
    inFrame_ = false;
    discarding_ = false;
    buffer_[0] = '\0';
}

void FrameParser::reset() {
    clearFrame();
    error_ = ParseError::None;
}

FrameParser::Status FrameParser::finishFrame(Command& output) {
    buffer_[length_] = '\0';
    Command parsed;
    const ParseError parseError = parseCommand(buffer_, length_, parsed);
    error_ = parseError;
    clearFrame();

    if (parseError != ParseError::None) {
        return Status::Invalid;
    }

    output = parsed;
    return Status::Ready;
}

FrameParser::Status FrameParser::push(char byte, Command& output) {
    if (!inFrame_) {
        if (byte == '[') {
            inFrame_ = true;
            length_ = 0;
            discarding_ = false;
            error_ = ParseError::None;
            buffer_[0] = '\0';
        }
        return Status::Incomplete;
    }

    // A new opening bracket always restarts the frame. This recovers cleanly
    // from a missing closing bracket without consuming the next valid command.
    if (byte == '[') {
        length_ = 0;
        discarding_ = false;
        error_ = ParseError::None;
        buffer_[0] = '\0';
        return Status::Incomplete;
    }

    if (byte == ']') {
        if (discarding_) {
            error_ = ParseError::TooLong;
            clearFrame();
            return Status::Invalid;
        }
        return finishFrame(output);
    }

    if (discarding_) {
        return Status::Incomplete;
    }

    if (length_ == kMaxCommandLength) {
        discarding_ = true;
        length_ = 0;
        error_ = ParseError::TooLong;
        return Status::Incomplete;
    }

    buffer_[length_] = byte;
    ++length_;
    return Status::Incomplete;
}

BitRingBuffer::BitRingBuffer()
    : readPosition_(0), writePosition_(0), size_(0), overflowed_(false) {
    clear();
}

bool BitRingBuffer::write(bool bit) {
    if (size_ == kBitBufferCapacity) {
        overflowed_ = true;
        return false;
    }

    bits_[writePosition_] = bit ? 1 : 0;
    writePosition_ = (writePosition_ + 1) % kBitBufferCapacity;
    ++size_;
    return true;
}

bool BitRingBuffer::readByte(char& byte) {
    if (size_ < 8) {
        return false;
    }

    unsigned int value = 0;
    for (int bit = 0; bit < 8; ++bit) {
        value = (value << 1) | bits_[readPosition_];
        readPosition_ = (readPosition_ + 1) % kBitBufferCapacity;
        --size_;
    }
    byte = static_cast<char>(value & 0xffu);
    return true;
}

void BitRingBuffer::clear() {
    readPosition_ = 0;
    writePosition_ = 0;
    size_ = 0;
    overflowed_ = false;
    for (std::size_t index = 0; index < kBitBufferCapacity; ++index) {
        bits_[index] = 0;
    }
}

} // namespace esc
