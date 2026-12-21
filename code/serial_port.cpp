#include "serial_port.h"

#include <algorithm>
#include <limits>

#ifdef _WIN32
#include <sstream>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace esc {
namespace {

#ifdef _WIN32

std::string windowsError(const std::string& operation) {
    const DWORD code = GetLastError();
    std::ostringstream message;
    message << operation << " (Windows error " << static_cast<unsigned long>(code) << ')';
    return message.str();
}

class NativeSerialPort : public SerialPort {
public:
    NativeSerialPort(const std::string& port, unsigned int baudRate,
                     unsigned int timeoutMs)
        : port_(port), baudRate_(baudRate), timeoutMs_(timeoutMs),
          handle_(INVALID_HANDLE_VALUE) {}

    ~NativeSerialPort() override { close(); }

    bool open(std::string& error) override {
        error.clear();
        if (isOpen()) {
            return true;
        }

        const std::string path = port_.compare(0, 4, "\\\\.\\") == 0
                                     ? port_
                                     : "\\\\.\\" + port_;
        handle_ = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (!isOpen()) {
            error = windowsError("failed to open " + port_);
            return false;
        }

        DCB settings = {};
        settings.DCBlength = sizeof(settings);
        if (!GetCommState(handle_, &settings)) {
            error = windowsError("failed to read serial settings");
            close();
            return false;
        }
        settings.BaudRate = baudRate_;
        settings.ByteSize = 8;
        settings.Parity = NOPARITY;
        settings.StopBits = ONESTOPBIT;
        settings.fBinary = TRUE;
        settings.fParity = FALSE;
        settings.fOutX = FALSE;
        settings.fInX = FALSE;
        settings.fOutxCtsFlow = FALSE;
        settings.fOutxDsrFlow = FALSE;
        settings.fDsrSensitivity = FALSE;
        settings.fAbortOnError = FALSE;
        settings.fErrorChar = FALSE;
        settings.fNull = FALSE;
        settings.fDtrControl = DTR_CONTROL_ENABLE;
        settings.fRtsControl = RTS_CONTROL_ENABLE;
        if (!SetCommState(handle_, &settings)) {
            error = windowsError("failed to configure serial port");
            close();
            return false;
        }

        COMMTIMEOUTS timeouts = {};
        timeouts.ReadTotalTimeoutConstant = timeoutMs_;
        timeouts.WriteTotalTimeoutConstant = timeoutMs_;
        if (!SetCommTimeouts(handle_, &timeouts)) {
            error = windowsError("failed to configure serial timeouts");
            close();
            return false;
        }

        PurgeComm(handle_, PURGE_RXCLEAR | PURGE_TXCLEAR);
        return true;
    }

    void close() override {
        if (isOpen()) {
            CloseHandle(handle_);
            handle_ = INVALID_HANDLE_VALUE;
        }
    }

    bool isOpen() const override { return handle_ != INVALID_HANDLE_VALUE; }

    bool write(const std::uint8_t* data, std::size_t size,
               std::size_t& written, std::string& error) override {
        error.clear();
        written = 0;
        if (!isOpen()) {
            error = "serial port is not open";
            return false;
        }
        if (size == 0) {
            return true;
        }

        const DWORD request = static_cast<DWORD>(
            std::min<std::size_t>(size, MAXDWORD));
        DWORD count = 0;
        if (!WriteFile(handle_, data, request, &count, 0)) {
            error = windowsError("serial write failed");
            return false;
        }
        written = static_cast<std::size_t>(count);
        return true;
    }

    bool read(std::uint8_t* data, std::size_t capacity,
              std::size_t& received, std::string& error) override {
        error.clear();
        received = 0;
        if (!isOpen()) {
            error = "serial port is not open";
            return false;
        }
        if (capacity == 0) {
            return true;
        }

        const DWORD request = static_cast<DWORD>(
            std::min<std::size_t>(capacity, MAXDWORD));
        DWORD count = 0;
        if (!ReadFile(handle_, data, request, &count, 0)) {
            error = windowsError("serial read failed");
            return false;
        }
        received = static_cast<std::size_t>(count);
        return true;
    }

private:
    std::string port_;
    unsigned int baudRate_;
    unsigned int timeoutMs_;
    HANDLE handle_;
};

#else

std::string posixError(const std::string& operation) {
    const int code = errno;
    return operation + ": " + std::strerror(code);
}

bool baudConstant(unsigned int baudRate, speed_t& speed) {
    switch (baudRate) {
    case 9600:
        speed = B9600;
        return true;
    case 19200:
        speed = B19200;
        return true;
    case 38400:
        speed = B38400;
        return true;
    case 57600:
        speed = B57600;
        return true;
    case 115200:
        speed = B115200;
        return true;
#ifdef B230400
    case 230400:
        speed = B230400;
        return true;
#endif
    default:
        return false;
    }
}

class NativeSerialPort : public SerialPort {
public:
    NativeSerialPort(const std::string& port, unsigned int baudRate,
                     unsigned int timeoutMs)
        : port_(port), baudRate_(baudRate), timeoutMs_(timeoutMs), fd_(-1) {}

    ~NativeSerialPort() override { close(); }

    bool open(std::string& error) override {
        error.clear();
        if (isOpen()) {
            return true;
        }

        speed_t speed = 0;
        if (!baudConstant(baudRate_, speed)) {
            error = "unsupported POSIX baud rate: " + std::to_string(baudRate_);
            return false;
        }

        fd_ = ::open(port_.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK);
        if (!isOpen()) {
            error = posixError("failed to open " + port_);
            return false;
        }

        termios settings = {};
        if (tcgetattr(fd_, &settings) != 0) {
            error = posixError("failed to read serial settings");
            close();
            return false;
        }

        cfsetispeed(&settings, speed);
        cfsetospeed(&settings, speed);
        settings.c_cflag &= static_cast<tcflag_t>(~(CSIZE | PARENB | CSTOPB));
#ifdef CRTSCTS
        settings.c_cflag &= static_cast<tcflag_t>(~CRTSCTS);
#endif
        settings.c_cflag |= CS8 | CLOCAL | CREAD;
        settings.c_iflag = 0;
        settings.c_oflag = 0;
        settings.c_lflag = 0;
        settings.c_cc[VMIN] = 0;
        settings.c_cc[VTIME] = 0;

        if (tcsetattr(fd_, TCSANOW, &settings) != 0) {
            error = posixError("failed to configure serial port");
            close();
            return false;
        }
        tcflush(fd_, TCIOFLUSH);
        return true;
    }

    void close() override {
        if (isOpen()) {
            ::close(fd_);
            fd_ = -1;
        }
    }

    bool isOpen() const override { return fd_ >= 0; }

    bool wait(short events, std::string& error) {
        pollfd descriptor = {};
        descriptor.fd = fd_;
        descriptor.events = events;
        const int timeout = static_cast<int>(std::min<unsigned int>(
            timeoutMs_, static_cast<unsigned int>(std::numeric_limits<int>::max())));
        const int result = poll(&descriptor, 1, timeout);
        if (result < 0) {
            error = posixError("serial poll failed");
            return false;
        }
        return true;
    }

    bool write(const std::uint8_t* data, std::size_t size,
               std::size_t& written, std::string& error) override {
        error.clear();
        written = 0;
        if (!isOpen()) {
            error = "serial port is not open";
            return false;
        }
        if (size == 0) {
            return true;
        }
        if (!wait(POLLOUT, error)) {
            return false;
        }

        const ssize_t result = ::write(fd_, data, std::min<std::size_t>(size, 4096));
        if (result > 0) {
            written = static_cast<std::size_t>(result);
            return true;
        }
        if (result == 0 || errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) {
            return true;
        }
        error = posixError("serial write failed");
        return false;
    }

    bool read(std::uint8_t* data, std::size_t capacity,
              std::size_t& received, std::string& error) override {
        error.clear();
        received = 0;
        if (!isOpen()) {
            error = "serial port is not open";
            return false;
        }
        if (capacity == 0) {
            return true;
        }
        if (!wait(POLLIN, error)) {
            return false;
        }

        const ssize_t result = ::read(fd_, data, std::min<std::size_t>(capacity, 4096));
        if (result > 0) {
            received = static_cast<std::size_t>(result);
            return true;
        }
        if (result == 0 || errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) {
            return true;
        }
        error = posixError("serial read failed");
        return false;
    }

private:
    std::string port_;
    unsigned int baudRate_;
    unsigned int timeoutMs_;
    int fd_;
};

#endif

} // namespace

std::unique_ptr<SerialPort> makeSerialPort(const std::string& port,
                                           unsigned int baudRate,
                                           unsigned int timeoutMs) {
    return std::unique_ptr<SerialPort>(
        new NativeSerialPort(port, baudRate, timeoutMs));
}

} // namespace esc
