#include "firmware_flasher.h"

#include <algorithm>
#include <thread>
#include <vector>

namespace esc {
namespace {

const std::size_t kMaxResponseLineLength = 256;

bool fail(std::string& error, const std::string& message) {
    error = message;
    return false;
}

int hexDigit(char value) {
    if (value >= '0' && value <= '9') {
        return value - '0';
    }
    if (value >= 'A' && value <= 'F') {
        return value - 'A' + 10;
    }
    if (value >= 'a' && value <= 'f') {
        return value - 'a' + 10;
    }
    return -1;
}

bool hexByte(const std::string& line, std::size_t position, std::uint8_t& value) {
    if (position + 1 >= line.size()) {
        return false;
    }
    const int high = hexDigit(line[position]);
    const int low = hexDigit(line[position + 1]);
    if (high < 0 || low < 0) {
        return false;
    }
    value = static_cast<std::uint8_t>((high << 4) | low);
    return true;
}

std::string lineError(std::size_t lineNumber, const std::string& message) {
    return "Intel HEX line " + std::to_string(lineNumber) + ": " + message;
}

bool validateRecord(const std::string& line, std::size_t lineNumber,
                    bool& sawData, bool& sawEof, std::uint64_t& addressBase,
                    std::string& error) {
    if (sawEof) {
        return fail(error, lineError(lineNumber, "record appears after EOF"));
    }
    if (line.size() < 11 || line[0] != ':') {
        return fail(error, lineError(lineNumber, "expected ':LLAAAATT...CC'"));
    }

    std::uint8_t byteCount = 0;
    if (!hexByte(line, 1, byteCount)) {
        return fail(error, lineError(lineNumber, "invalid byte count"));
    }
    const std::size_t expectedLength = 11 + static_cast<std::size_t>(byteCount) * 2;
    if (line.size() != expectedLength) {
        return fail(error, lineError(lineNumber, "byte count does not match record length"));
    }

    std::vector<std::uint8_t> bytes;
    bytes.reserve(static_cast<std::size_t>(byteCount) + 5);
    for (std::size_t position = 1; position < line.size(); position += 2) {
        std::uint8_t value = 0;
        if (!hexByte(line, position, value)) {
            return fail(error, lineError(lineNumber, "invalid hexadecimal digit"));
        }
        bytes.push_back(value);
    }

    unsigned int checksum = 0;
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        checksum = (checksum + bytes[index]) & 0xffu;
    }
    if (checksum != 0) {
        return fail(error, lineError(lineNumber, "checksum mismatch"));
    }

    const std::size_t address = (static_cast<std::size_t>(bytes[1]) << 8) | bytes[2];
    const std::uint8_t type = bytes[3];
    const std::uint8_t* recordData = bytes.data() + 4;

    switch (type) {
    case 0x00: {
        const std::uint64_t end = addressBase + address + byteCount;
        if (end > 0x100000000ULL) {
            return fail(error, lineError(lineNumber, "data exceeds the 32-bit address space"));
        }
        if (byteCount > 0) {
            sawData = true;
        }
        break;
    }
    case 0x01:
        if (byteCount != 0 || address != 0) {
            return fail(error, lineError(lineNumber, "malformed EOF record"));
        }
        sawEof = true;
        break;
    case 0x02:
        if (byteCount != 2 || address != 0) {
            return fail(error, lineError(lineNumber, "malformed extended-segment record"));
        }
        addressBase = (static_cast<std::uint64_t>(recordData[0]) << 12) |
                      (static_cast<std::uint64_t>(recordData[1]) << 4);
        break;
    case 0x04:
        if (byteCount != 2 || address != 0) {
            return fail(error, lineError(lineNumber, "malformed extended-linear record"));
        }
        addressBase = (static_cast<std::uint64_t>(recordData[0]) << 24) |
                      (static_cast<std::uint64_t>(recordData[1]) << 16);
        break;
    case 0x03:
    case 0x05:
        if (byteCount != 4 || address != 0) {
            return fail(error, lineError(lineNumber, "malformed start-address record"));
        }
        break;
    default:
        return fail(error, lineError(lineNumber, "unsupported record type"));
    }
    return true;
}

} // namespace

FlashOptions::FlashOptions()
    : chunkSize(32), timeoutMs(2000), handshakeAttempts(3) {}

FirmwareFlasher::FirmwareFlasher(SerialPort& serial, const FlashOptions& options)
    : serial_(serial), options_(options) {}

bool FirmwareFlasher::validateIntelHex(const std::string& data, std::string& error) {
    error.clear();
    if (data.empty()) {
        return fail(error, "firmware file is empty");
    }
    if (data.size() > kMaxFirmwareFileSize) {
        return fail(error, "firmware file exceeds the 16 MiB safety limit");
    }

    std::size_t position = 0;
    std::size_t lineNumber = 1;
    bool sawData = false;
    bool sawEof = false;
    std::uint64_t addressBase = 0;

    while (position < data.size()) {
        const std::size_t newline = data.find('\n', position);
        const std::size_t end = newline == std::string::npos ? data.size() : newline;
        std::string line = data.substr(position, end - position);
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line.empty()) {
            return fail(error, lineError(lineNumber, "blank lines are not allowed"));
        }
        if (!validateRecord(line, lineNumber, sawData, sawEof, addressBase, error)) {
            return false;
        }

        ++lineNumber;
        position = newline == std::string::npos ? data.size() : newline + 1;
    }

    if (!sawEof) {
        return fail(error, "Intel HEX file has no EOF record");
    }
    if (!sawData) {
        return fail(error, "Intel HEX file contains no firmware data");
    }
    return true;
}

bool FirmwareFlasher::writeAll(const std::uint8_t* data, std::size_t size,
                               std::string& error) {
    std::size_t offset = 0;
    const Clock::time_point deadline =
        Clock::now() + std::chrono::milliseconds(options_.timeoutMs);

    while (offset < size) {
        if (Clock::now() >= deadline) {
            return fail(error, "timed out while writing to serial port");
        }

        std::size_t written = 0;
        if (!serial_.write(data + offset, size - offset, written, error)) {
            return false;
        }
        if (written == 0 || written > size - offset) {
            return fail(error, "serial driver made no valid write progress");
        }
        offset += written;
    }
    return true;
}

bool FirmwareFlasher::readLine(Clock::time_point deadline, std::string& line,
                               std::string& error) {
    for (;;) {
        const std::size_t newline = pendingInput_.find('\n');
        if (newline != std::string::npos) {
            line = pendingInput_.substr(0, newline);
            pendingInput_.erase(0, newline + 1);
            if (!line.empty() && line[line.size() - 1] == '\r') {
                line.erase(line.size() - 1);
            }
            return true;
        }
        if (pendingInput_.size() > kMaxResponseLineLength) {
            pendingInput_.clear();
            return fail(error, "serial response line exceeds 256 characters");
        }
        if (Clock::now() >= deadline) {
            return fail(error, "timed out waiting for serial response");
        }

        std::uint8_t buffer[256];
        std::size_t received = 0;
        if (!serial_.read(buffer, sizeof(buffer), received, error)) {
            return false;
        }
        if (received > sizeof(buffer)) {
            return fail(error, "serial driver returned an invalid byte count");
        }
        if (received == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        } else {
            pendingInput_.append(reinterpret_cast<const char*>(buffer), received);
        }
    }
}

bool FirmwareFlasher::waitForResponse(const std::string& expected,
                                      std::ostream& log, std::string& error) {
    const Clock::time_point deadline =
        Clock::now() + std::chrono::milliseconds(options_.timeoutMs);

    for (;;) {
        std::string line;
        if (!readLine(deadline, line, error)) {
            return false;
        }
        if (line == expected) {
            return true;
        }
        if (line.compare(0, 5, "ERROR") == 0) {
            return fail(error, "device reported: " + line);
        }
        if (!line.empty()) {
            log << "Ignoring device message: " << line << '\n';
        }
        if (Clock::now() >= deadline) {
            return fail(error, "timed out waiting for " + expected);
        }
    }
}

bool FirmwareFlasher::flash(std::istream& firmware, std::ostream& log,
                            std::string& error) {
    error.clear();
    pendingInput_.clear();

    if (options_.chunkSize == 0 || options_.chunkSize > 1024) {
        return fail(error, "chunk size must be between 1 and 1024 bytes");
    }
    if (options_.timeoutMs == 0 || options_.timeoutMs > 60000) {
        return fail(error, "timeout must be between 1 and 60000 ms");
    }
    if (options_.handshakeAttempts == 0 || options_.handshakeAttempts > 100) {
        return fail(error, "handshake attempts must be between 1 and 100");
    }

    std::string data;
    char buffer[4096];
    for (;;) {
        firmware.read(buffer, sizeof(buffer));
        const std::streamsize count = firmware.gcount();
        if (count > 0) {
            const std::size_t size = static_cast<std::size_t>(count);
            if (size > kMaxFirmwareFileSize - data.size()) {
                return fail(error, "firmware file exceeds the 16 MiB safety limit");
            }
            data.append(buffer, size);
        }
        if (firmware.eof()) {
            break;
        }
        if (!firmware) {
            return fail(error, "failed while reading firmware file");
        }
        if (count == 0) {
            return fail(error, "firmware stream made no read progress");
        }
    }
    if (!validateIntelHex(data, error)) {
        return false;
    }
    if (!serial_.isOpen()) {
        return fail(error, "serial port is not open");
    }

    log << "Validated Intel HEX image (" << data.size() << " source bytes).\n";

    const std::string question = "Ready for Hex?\n";
    bool ready = false;
    std::string lastError;
    for (unsigned int attempt = 1; attempt <= options_.handshakeAttempts; ++attempt) {
        if (!writeAll(reinterpret_cast<const std::uint8_t*>(question.data()),
                      question.size(), lastError)) {
            error = lastError;
            return false;
        }
        if (waitForResponse("READY", log, lastError)) {
            ready = true;
            break;
        }
        log << "Handshake attempt " << attempt << " failed: " << lastError << '\n';
    }
    if (!ready) {
        return fail(error, "Arduino did not become ready after " +
                               std::to_string(options_.handshakeAttempts) +
                               " attempt(s): " + lastError);
    }

    const std::size_t chunkCount =
        (data.size() + options_.chunkSize - 1) / options_.chunkSize;
    std::size_t offset = 0;
    std::size_t chunkIndex = 0;
    while (offset < data.size()) {
        const std::size_t size = std::min(options_.chunkSize, data.size() - offset);
        ++chunkIndex;

        if (!writeAll(reinterpret_cast<const std::uint8_t*>(data.data()) + offset,
                      size, error)) {
            return fail(error, "failed sending chunk " + std::to_string(chunkIndex) +
                                   " at source byte " + std::to_string(offset) +
                                   ": " + error);
        }
        if (!waitForResponse("PACKET RECEIVED", log, error)) {
            return fail(error, "chunk " + std::to_string(chunkIndex) +
                                   " was not acknowledged at source byte " +
                                   std::to_string(offset) +
                                   "; aborting so the transfer can be restarted safely: " +
                                   error);
        }

        offset += size;
        log << "Acknowledged " << offset << '/' << data.size() << " bytes (chunk "
            << chunkIndex << '/' << chunkCount << ")\n";
    }

    log << "Firmware transfer complete; all chunks were acknowledged.\n";
    return true;
}

} // namespace esc
