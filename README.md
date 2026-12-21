# Realistic Humanoid Robots

Design notes, progress images, and host-side tools for a planned fleet of realistic-looking humanoid household-assistant robots.

> **Safety/status:** This repository does **not** contain production motor firmware. The ESC program is a host-side commutation simulator; it does not access GPIO or MCU registers. Do not connect its output directly to a power stage. A real implementation still needs rotor-position feedback, current limiting, shoot-through/dead-time protection, thermal protection, communication-loss handling, and an independent hardware emergency stop.

## Host tools

### ESC simulator

The simulator provides strict command parsing, bounded frame/bit buffers, and a six-step commutation model with explicit freewheel and braking states.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

./build/esc-simulator '[FORWARD 5 5 5]' --ticks 6 '[BRAKE 0 0]'
# Or provide one command per line on standard input:
printf '[REVERSE 10 10 10]\n[BRAKE 0 0]\n' | ./build/esc-simulator
```

See [docs/protocol.md](docs/protocol.md) for the command grammar and simulator limits.

### ESC firmware flasher

`esc-flasher` transfers an Intel HEX **source file** through a separately programmed Arduino ESC-overseer sketch. The overseer sketch is not included in this repository; a generic ESC cannot be flashed by this tool without compatible bootloader/overseer firmware.

```sh
# Windows
./build/Debug/esc-flasher.exe --port COM5 --file firmware.hex

# Linux/macOS (supported POSIX baud rates depend on the platform)
./build/esc-flasher --port /dev/ttyACM0 --file firmware.hex
```

Options are available through `--help`. The tool validates the complete HEX file before opening the port, uses bounded timeouts and handshake retries, handles partial serial I/O, and requires `PACKET RECEIVED` after every chunk. An unacknowledged chunk aborts the transfer rather than being blindly written twice. Opening a serial port may reset an Arduino, so run the compatible overseer sketch and follow its bootloader procedure.

A successful result means all source chunks were acknowledged; it is not an independent verification of the physical ESC flash.

## Tests

```sh
ctest --test-dir build --output-on-failure
```

The tests require no hardware or third-party test framework. They cover command boundaries, malformed frames, bit-queue wraparound/overflow, commutation safety, nudge completion, Intel HEX validation, fragmented serial I/O, timeouts, and acknowledgement failures.

## Repository layout

- `code/` — portable C++11 simulator, protocol, serial adapter, and flasher.
- `tests/` — host-side regression tests.
- `docs/` — command/transfer protocol and preserved ESC hardware notes.
- `progress-shots/` — historical progress images.
- Root image/PDF files — hardware, PCB, pulley, and manufacturing design assets.

The original experimental programs relied on global state flags, Windows-only headers, hard-coded paths, and unbounded retry loops. Those have been replaced by the testable components above; the useful pin mapping and target-hardware notes are preserved in [docs/esc-hardware-notes.md](docs/esc-hardware-notes.md).
