#include "firmware_flasher.h"

#include "test_harness.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::string record(std::uint8_t type, std::size_t address,
                   const std::vector<std::uint8_t>& data) {
    static const char digits[] = "0123456789ABCDEF";
    std::vector<std::uint8_t> bytes;
    bytes.push_back(static_cast<std::uint8_t>(data.size()));
    bytes.push_back(static_cast<std::uint8_t>((address >> 8) & 0xff));
    bytes.push_back(static_cast<std::uint8_t>(address & 0xff));
    bytes.push_back(type);
    bytes.insert(bytes.end(), data.begin(), data.end());

    unsigned int sum = 0;
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        sum += bytes[index];
    }
    bytes.push_back(static_cast<std::uint8_t>((0u - sum) & 0xffu));

    std::string line = ":";
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        line += digits[(bytes[index] >> 4) & 0x0f];
        line += digits[bytes[index] & 0x0f];
    }
    return line;
}

std::string dataRecord() {
    return record(0x00, 0, std::vector<std::uint8_t>{1, 2, 3, 4});
}

std::string eofRecord() {
    return record(0x01, 0, std::vector<std::uint8_t>());
}

std::string validImage() {
    return dataRecord() + "\n" + eofRecord() + "\n";
}

class FakeSerialPort : public esc::SerialPort {
public:
    FakeSerialPort()
        : open_(true), maxWrite_(1024), maxRead_(1024), zeroWrite_(false),
          failWrites_(false), failReads_(false) {}

    bool open(std::string& error) override {
        error.clear();
        open_ = true;
        return true;
    }
    void close() override { open_ = false; }
    bool isOpen() const override { return open_; }

    bool write(const std::uint8_t* data, std::size_t size,
               std::size_t& written, std::string& error) override {
        error.clear();
        written = 0;
        if (failWrites_) {
            error = "injected write failure";
            return false;
        }
        if (zeroWrite_) {
            return true;
        }
        written = std::min(size, maxWrite_);
        written_.insert(written_.end(), data, data + written);
        return true;
    }

    bool read(std::uint8_t* data, std::size_t capacity,
              std::size_t& received, std::string& error) override {
        error.clear();
        received = 0;
        if (failReads_) {
            error = "injected read failure";
            return false;
        }
        const std::size_t count =
            std::min(capacity, std::min(maxRead_, input_.size()));
        for (std::size_t index = 0; index < count; ++index) {
            data[index] = input_.front();
            input_.pop_front();
        }
        received = count;
        return true;
    }

    void queueInput(const std::string& text) {
        input_.insert(input_.end(), text.begin(), text.end());
    }

    std::string writtenText() const {
        return std::string(written_.begin(), written_.end());
    }

    bool open_;
    std::size_t maxWrite_;
    std::size_t maxRead_;
    bool zeroWrite_;
    bool failWrites_;
    bool failReads_;
    std::deque<std::uint8_t> input_;
    std::vector<std::uint8_t> written_;
};

void testHexValidation() {
    std::string error;
    CHECK(esc::FirmwareFlasher::validateIntelHex(validImage(), error));

    std::string windowsImage = dataRecord() + "\r\n" + eofRecord() + "\r\n";
    CHECK(esc::FirmwareFlasher::validateIntelHex(windowsImage, error));

    std::string lower = validImage();
    for (std::size_t index = 0; index < lower.size(); ++index) {
        lower[index] = static_cast<char>(
            std::tolower(static_cast<unsigned char>(lower[index])));
    }
    CHECK(esc::FirmwareFlasher::validateIntelHex(lower, error));

    const std::string extended =
        record(0x04, 0, std::vector<std::uint8_t>{0, 1}) + "\n" +
        record(0x00, 0x10, std::vector<std::uint8_t>{9, 8}) + "\n" +
        record(0x05, 0, std::vector<std::uint8_t>{0, 0, 0, 0}) + "\n" +
        eofRecord() + "\n";
    CHECK(esc::FirmwareFlasher::validateIntelHex(extended, error));
}

void testInvalidHex() {
    std::string error;
    CHECK(!esc::FirmwareFlasher::validateIntelHex("", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(dataRecord() + "\n", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(eofRecord() + "\n", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(validImage() + "\n", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(
        validImage() + dataRecord() + "\n", error));

    std::string badChecksum = validImage();
    const std::size_t checksum = badChecksum.find('\n') - 2;
    badChecksum[checksum] = badChecksum[checksum] == '0' ? '1' : '0';
    CHECK(!esc::FirmwareFlasher::validateIntelHex(badChecksum, error));
    CHECK(error.find("checksum") != std::string::npos);

    CHECK(!esc::FirmwareFlasher::validateIntelHex(":0400000001020304F2\n", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(":04000000010203G4F2\n" + eofRecord(), error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(
        record(0x06, 0, std::vector<std::uint8_t>()) + "\n" + eofRecord(), error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(
        record(0x01, 0, std::vector<std::uint8_t>{1}) + "\n", error));
    CHECK(!esc::FirmwareFlasher::validateIntelHex(
        record(0x02, 0, std::vector<std::uint8_t>{1}) + "\n" + eofRecord(), error));

    const std::string overflow =
        record(0x04, 0, std::vector<std::uint8_t>{0xff, 0xff}) + "\n" +
        record(0x00, 0xffff, std::vector<std::uint8_t>{1, 2}) + "\n" +
        eofRecord() + "\n";
    CHECK(!esc::FirmwareFlasher::validateIntelHex(overflow, error));
    CHECK(error.find("32-bit") != std::string::npos);
}

void testSuccessfulFragmentedTransfer() {
    const std::string image = validImage();
    FakeSerialPort serial;
    serial.maxWrite_ = 3;
    serial.maxRead_ = 2;
    serial.queueInput("BOOTING\r\nREADY\r\n");
    for (int index = 0; index < 20; ++index) {
        serial.queueInput("PACKET RECEIVED\r\n");
    }

    esc::FlashOptions options;
    options.chunkSize = 7;
    options.timeoutMs = 20;
    options.handshakeAttempts = 1;
    esc::FirmwareFlasher flasher(serial, options);
    std::istringstream input(image);
    std::ostringstream log;
    std::string error;
    CHECK(flasher.flash(input, log, error));
    CHECK(error.empty());
    CHECK(serial.writtenText() == "Ready for Hex?\n" + image);
    CHECK(log.str().find("Firmware transfer complete") != std::string::npos);
    CHECK(log.str().find("Ignoring device message: BOOTING") != std::string::npos);
}

void testExactChunkMultipleDoesNotSendEmptyPacket() {
    const std::string image = validImage();
    CHECK(image.size() % 8 == 0);
    FakeSerialPort serial;
    serial.queueInput("READY\n");
    for (int index = 0; index < 4; ++index) {
        serial.queueInput("PACKET RECEIVED\n");
    }

    esc::FlashOptions options;
    options.chunkSize = 8;
    options.timeoutMs = 20;
    options.handshakeAttempts = 1;
    esc::FirmwareFlasher flasher(serial, options);
    std::istringstream input(image);
    std::ostringstream log;
    std::string error;
    CHECK(flasher.flash(input, log, error));
    CHECK(serial.writtenText() == "Ready for Hex?\n" + image);
}

void testHandshakeTimeoutIsBounded() {
    FakeSerialPort serial;
    esc::FlashOptions options;
    options.timeoutMs = 2;
    options.handshakeAttempts = 2;
    esc::FirmwareFlasher flasher(serial, options);
    std::istringstream input(validImage());
    std::ostringstream log;
    std::string error;
    CHECK(!flasher.flash(input, log, error));
    CHECK(error.find("did not become ready") != std::string::npos);
    CHECK(serial.writtenText() == "Ready for Hex?\nReady for Hex?\n");
}

void testUnacknowledgedChunkIsNotRetried() {
    const std::string image = validImage();
    FakeSerialPort serial;
    serial.queueInput("READY\n");
    esc::FlashOptions options;
    options.chunkSize = 8;
    options.timeoutMs = 2;
    options.handshakeAttempts = 1;
    esc::FirmwareFlasher flasher(serial, options);
    std::istringstream input(image);
    std::ostringstream log;
    std::string error;
    CHECK(!flasher.flash(input, log, error));
    CHECK(error.find("aborting") != std::string::npos);
    CHECK(serial.writtenText() == "Ready for Hex?\n" + image.substr(0, 8));
}

void testDeviceAndDriverFailures() {
    {
        FakeSerialPort serial;
        serial.queueInput("ERROR invalid firmware\nREADY\n");
        esc::FlashOptions options;
        options.handshakeAttempts = 1;
        options.timeoutMs = 5;
        esc::FirmwareFlasher flasher(serial, options);
        std::istringstream input(validImage());
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(error.find("device reported") != std::string::npos);
        CHECK(serial.writtenText() == "Ready for Hex?\n");
    }
    {
        FakeSerialPort serial;
        serial.zeroWrite_ = true;
        esc::FirmwareFlasher flasher(serial);
        std::istringstream input(validImage());
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(error.find("write progress") != std::string::npos);
    }
    {
        FakeSerialPort serial;
        serial.failReads_ = true;
        esc::FlashOptions options;
        options.handshakeAttempts = 1;
        esc::FirmwareFlasher flasher(serial, options);
        std::istringstream input(validImage());
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(error.find("injected read failure") != std::string::npos);
    }
}

void testRejectsBeforeWriting() {
    {
        FakeSerialPort serial;
        esc::FirmwareFlasher flasher(serial);
        std::istringstream input("not hex");
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(serial.written_.empty());
    }
    {
        FakeSerialPort serial;
        serial.queueInput(std::string(300, 'X'));
        esc::FlashOptions options;
        options.handshakeAttempts = 1;
        options.timeoutMs = 100;
        esc::FirmwareFlasher flasher(serial, options);
        std::istringstream input(validImage());
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(error.find("exceeds 256") != std::string::npos);
    }
    {
        FakeSerialPort serial;
        esc::FirmwareFlasher flasher(serial);
        const std::string oversized(
            esc::FirmwareFlasher::kMaxFirmwareFileSize + 1, '0');
        std::istringstream input(oversized);
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(error.find("16 MiB") != std::string::npos);
        CHECK(serial.written_.empty());
    }
    {
        FakeSerialPort serial;
        esc::FlashOptions options;
        options.chunkSize = 0;
        esc::FirmwareFlasher flasher(serial, options);
        std::istringstream input(validImage());
        std::ostringstream log;
        std::string error;
        CHECK(!flasher.flash(input, log, error));
        CHECK(serial.written_.empty());
    }
}

} // namespace

int main() {
    testHexValidation();
    testInvalidHex();
    testSuccessfulFragmentedTransfer();
    testExactChunkMultipleDoesNotSendEmptyPacket();
    testHandshakeTimeoutIsBounded();
    testUnacknowledgedChunkIsNotRetried();
    testDeviceAndDriverFailures();
    testRejectsBeforeWriting();
    return test::result();
}
