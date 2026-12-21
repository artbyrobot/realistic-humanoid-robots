#ifndef REALISTIC_HUMANOID_ROBOTS_SERIAL_PORT_H
#define REALISTIC_HUMANOID_ROBOTS_SERIAL_PORT_H

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace esc {

class SerialPort {
public:
    SerialPort() = default;
    SerialPort(const SerialPort&) = delete;
    SerialPort& operator=(const SerialPort&) = delete;
    virtual ~SerialPort() {}

    virtual bool open(std::string& error) = 0;
    virtual void close() = 0;
    virtual bool isOpen() const = 0;

    // write() may perform a partial write. read() returns true with received==0
    // on timeout. Both return false only for an actual I/O or configuration error.
    virtual bool write(const std::uint8_t* data, std::size_t size,
                       std::size_t& written, std::string& error) = 0;
    virtual bool read(std::uint8_t* data, std::size_t capacity,
                      std::size_t& received, std::string& error) = 0;
};

// Creates a Windows COM-port or POSIX serial-port adapter. The caller owns the
// returned object; no port is opened until open() is called.
std::unique_ptr<SerialPort> makeSerialPort(const std::string& port,
                                           unsigned int baudRate,
                                           unsigned int timeoutMs);

} // namespace esc

#endif
