#ifndef REALISTIC_HUMANOID_ROBOTS_FIRMWARE_FLASHER_H
#define REALISTIC_HUMANOID_ROBOTS_FIRMWARE_FLASHER_H

#include "serial_port.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <string>

namespace esc {

struct FlashOptions {
    std::size_t chunkSize;
    unsigned int timeoutMs;
    unsigned int handshakeAttempts;

    FlashOptions();
};

class FirmwareFlasher {
public:
    static const std::size_t kMaxFirmwareFileSize = 16 * 1024 * 1024;

    explicit FirmwareFlasher(SerialPort& serial,
                             const FlashOptions& options = FlashOptions());

    // Validates the complete input before sending anything. Each data chunk is
    // sent once and must be acknowledged; an aborted transfer must be restarted
    // from the beginning rather than blindly retrying a potentially written chunk.
    bool flash(std::istream& firmware, std::ostream& log, std::string& error);

    // Supports standard Intel HEX data, EOF, extended-address, and start-address
    // records. Requires at least one data record and exactly one final EOF.
    static bool validateIntelHex(const std::string& data, std::string& error);

private:
    typedef std::chrono::steady_clock Clock;

    bool writeAll(const std::uint8_t* data, std::size_t size, std::string& error);
    bool readLine(Clock::time_point deadline, std::string& line, std::string& error);
    bool waitForResponse(const std::string& expected, std::ostream& log,
                         std::string& error);

    SerialPort& serial_;
    FlashOptions options_;
    std::string pendingInput_;
};

} // namespace esc

#endif
