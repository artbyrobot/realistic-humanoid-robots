#ifndef REALISTIC_HUMANOID_ROBOTS_ESC_PROTOCOL_H
#define REALISTIC_HUMANOID_ROBOTS_ESC_PROTOCOL_H

#include <cstddef>
#include <cstdint>

namespace esc {

// Command text excludes the surrounding '[' and ']' characters.
const std::size_t kMaxCommandLength = 32;
const std::size_t kBitBufferCapacity = 256;

enum class CommandType {
    Forward,
    Reverse,
    Brake,
    ForwardNudge,
    BackwardNudge
};

struct Command {
    CommandType type;
    int acceleration; // Forward/reverse acceleration or brake deceleration (0-10).
    int speed;        // Forward/reverse/nudge speed (0-10).
    int power;        // Duty cycle in tenths: 0 means 0%, 10 means 100%.
    int rotations;    // Nudge distance (0-100), zero for other commands.

    Command();
};

enum class ParseError {
    None,
    Empty,
    TooLong,
    UnknownCommand,
    InvalidFormat,
    OutOfRange
};

// Parses a complete command without brackets. On failure, output is unchanged.
ParseError parseCommand(const char* text, std::size_t length, Command& output);
bool isValidCommand(const Command& command);
const char* parseErrorMessage(ParseError error);
const char* commandTypeName(CommandType type);

// Incremental ASCII frame parser. It resynchronizes on '[' and bounds every
// frame, so malformed input cannot overflow the command buffer.
class FrameParser {
public:
    enum class Status {
        Incomplete,
        Ready,
        Invalid
    };

    FrameParser();

    Status push(char byte, Command& output);
    ParseError error() const { return error_; }
    void reset();

private:
    Status finishFrame(Command& output);
    void clearFrame();

    char buffer_[kMaxCommandLength + 1];
    std::size_t length_;
    bool inFrame_;
    bool discarding_;
    ParseError error_;
};

// Fixed-size, allocation-free MSB-first bit queue modeled by the host tests.
// A full queue rejects new bits and sets an overflow flag rather than silently
// overwriting unread data. MCU ISR/main integration must add port-specific
// critical sections or atomics; this class alone is not a concurrency primitive.
class BitRingBuffer {
public:
    BitRingBuffer();

    bool write(bool bit);
    bool readByte(char& byte);
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return kBitBufferCapacity; }
    bool overflowed() const { return overflowed_; }
    void clearOverflow() { overflowed_ = false; }
    void clear();

private:
    std::uint8_t bits_[kBitBufferCapacity];
    std::size_t readPosition_;
    std::size_t writePosition_;
    std::size_t size_;
    bool overflowed_;
};

} // namespace esc

#endif
