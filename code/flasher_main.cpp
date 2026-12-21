#include "firmware_flasher.h"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>

namespace {

void printUsage(const char* program) {
    std::cout << "Usage: " << program
              << " --port PORT --file FIRMWARE.hex [options]\n\n"
              << "Options:\n"
              << "  --baud N                 Serial baud rate (default: 115200)\n"
              << "  --chunk-size N           Bytes per chunk, 1-1024 (default: 32)\n"
              << "  --timeout-ms N           Response timeout, 1-60000 (default: 2000)\n"
              << "  --handshake-attempts N   Ready retries, 1-100 (default: 3)\n"
              << "  -h, --help               Show this help\n\n"
              << "Windows example: " << program
              << " --port COM5 --file firmware.hex\n"
              << "Linux example:   " << program
              << " --port /dev/ttyACM0 --file firmware.hex\n";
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

bool readFile(const std::string& path, std::string& data, std::string& error) {
    std::ifstream input(path.c_str(), std::ios::in | std::ios::binary);
    if (!input.is_open()) {
        error = "failed to open firmware file: " + path;
        return false;
    }

    data.clear();
    char buffer[4096];
    for (;;) {
        input.read(buffer, sizeof(buffer));
        const std::streamsize count = input.gcount();
        if (count > 0) {
            const std::size_t size = static_cast<std::size_t>(count);
            if (size > esc::FirmwareFlasher::kMaxFirmwareFileSize - data.size()) {
                error = "firmware file exceeds the 16 MiB safety limit";
                return false;
            }
            data.append(buffer, size);
        }
        if (input.eof()) {
            break;
        }
        if (!input) {
            error = "failed while reading firmware file: " + path;
            return false;
        }
        if (count == 0) {
            error = "firmware stream made no read progress: " + path;
            return false;
        }
    }
    return true;
}

} // namespace

int main(int argc, char** argv) {
    std::string port;
    std::string file;
    unsigned int baudRate = 115200;
    esc::FlashOptions options;

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--help" || argument == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        if (argument != "--port" && argument != "--file" &&
            argument != "--baud" && argument != "--chunk-size" &&
            argument != "--timeout-ms" && argument != "--handshake-attempts") {
            std::cerr << "error: unknown argument: " << argument << '\n';
            printUsage(argv[0]);
            return 2;
        }
        if (index + 1 >= argc) {
            std::cerr << "error: " << argument << " requires a value\n";
            return 2;
        }

        const std::string value = argv[++index];
        if (argument == "--port") {
            port = value;
        } else if (argument == "--file") {
            file = value;
        } else {
            unsigned int numericValue = 0;
            if (!parseUnsigned(value, numericValue)) {
                std::cerr << "error: invalid numeric value for " << argument
                          << ": " << value << '\n';
                return 2;
            }
            if (argument == "--baud") {
                baudRate = numericValue;
            } else if (argument == "--chunk-size") {
                options.chunkSize = numericValue;
            } else if (argument == "--timeout-ms") {
                options.timeoutMs = numericValue;
            } else {
                options.handshakeAttempts = numericValue;
            }
        }
    }

    if (port.empty() || file.empty() || baudRate == 0) {
        std::cerr << "error: --port, --file, and a nonzero --baud are required\n";
        printUsage(argv[0]);
        return 2;
    }
    if (options.chunkSize == 0 || options.chunkSize > 1024 ||
        options.timeoutMs == 0 || options.timeoutMs > 60000 ||
        options.handshakeAttempts == 0 || options.handshakeAttempts > 100) {
        std::cerr << "error: chunk size, timeout, or handshake attempts is out of range\n";
        return 2;
    }

    std::string data;
    std::string error;
    if (!readFile(file, data, error)) {
        std::cerr << "error: " << error << '\n';
        return 1;
    }
    // Validate before opening the port, since opening an Arduino serial port can
    // reset the board. flash() validates again on the exact stream it sends.
    if (!esc::FirmwareFlasher::validateIntelHex(data, error)) {
        std::cerr << "error: " << error << '\n';
        return 1;
    }

    std::unique_ptr<esc::SerialPort> serial =
        esc::makeSerialPort(port, baudRate, options.timeoutMs);
    if (!serial->open(error)) {
        std::cerr << "error: " << error << '\n';
        return 1;
    }

    std::istringstream firmware(data);
    esc::FirmwareFlasher flasher(*serial, options);
    if (!flasher.flash(firmware, std::cout, error)) {
        std::cerr << "error: " << error << '\n';
        return 1;
    }
    return 0;
}
