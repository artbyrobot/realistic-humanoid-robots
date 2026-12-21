# ESC host protocol and simulation

## Commands

A framed command is ASCII text surrounded by `[` and `]`:

```text
[FORWARD 5 5 5]
```

Command names are case-insensitive. Spaces, tabs, and newlines between tokens are accepted. Command text is limited to 32 bytes excluding brackets. Every numeric argument is decimal; signs, fractions, trailing arguments, and missing arguments are rejected. Parsing never modifies the destination command when it fails.

| Command | Arguments | Ranges |
| --- | --- | --- |
| `FORWARD a s p` | acceleration, speed, power | each 0–10 |
| `REVERSE a s p` | acceleration, speed, power | each 0–10 |
| `BRAKE d p` | deceleration, power | each 0–10 |
| `FORWARD NUDGE s p r` | speed, power, rotations | speed/power 0–10; rotations 0–100 |
| `BACKWARD NUDGE s p r` | speed, power, rotations | speed/power 0–10; rotations 0–100 |

Power is measured in tenths of duty cycle: `0` requests 0%, `5` requests 50%, and `10` requests 100%. Zero speed, zero power, or zero nudge rotations produces freewheel output. Any brake command with zero power also freewheels; nonzero brake power selects the simulator's low-side braking state.

The original parser accidentally rejected valid boundary values such as `0` and `10` for continuous motion and accepted commands with trailing garbage. The new grammar accepts the full documented ranges and requires the exact argument count.

## Framing and bit reception

`FrameParser` accepts one byte at a time:

- Bytes outside a frame are ignored until `[`.
- Another `[` inside a frame restarts it, allowing recovery from a missing `]`.
- `]` completes the frame; empty, malformed, unknown, and oversized frames return `Invalid`.
- Oversized frames are discarded through their closing bracket without a buffer overflow.
- A malformed frame passed to `EscSimulator` causes all simulated gates to turn off.

`BitRingBuffer` is a fixed 256-bit, allocation-free queue. Bytes are decoded most-significant-bit first. If full, it rejects new bits and sets `overflowed()` rather than overwriting unread information. The communication producer should treat that flag as a reception fault and clear/resynchronize the stream. The class does not itself make ISR/main access thread-safe; an MCU port must add suitable critical sections or atomics for its word sizes and memory model.

The protocol currently has framing but no command checksum or sequence number. Add integrity protection and replay handling before using a similar protocol for physical motion control.

## Simulation model

`EscSimulator` starts in `Freewheel` with every gate off. Running output uses a six-step table with one high-side and one low-side gate on different phases. `outputsAreSafe` rejects any state where both gates on one phase are enabled or duty cycle exceeds 100%.

`tick()` advances exactly one commutation step. Forward increments through the table and reverse decrements through it. A nudge converts rotations using the configured `--steps N` value (60 by default) and automatically freewheels after its final step.

This is a discrete host model, not a physics or timing simulation. Acceleration and nonzero speed values are parsed and retained, but `tick()` does not calculate real acceleration curves, commutation intervals, motor load, or rotor position. No physical GPIO is accessed.

## Arduino transfer protocol

The flasher expects an external Arduino overseer/bootloader implementation with this behavior:

1. Receive `Ready for Hex?\n` and respond with a line containing `READY`.
2. Receive raw chunks of the validated Intel HEX **source file** (by default 32 bytes per chunk).
3. After each chunk, respond with a line containing `PACKET RECEIVED`.
4. Optionally emit other log lines; the host ignores them while waiting. Lines beginning with `ERROR` are treated as failures.

`READ`/`WRITE` timeouts are bounded. Handshake attempts are retried up to the configured limit. Data chunks are sent only once: if an acknowledgement fails, the host aborts and asks the operator to restart because the device may already have consumed the chunk. CRLF and LF responses, partial reads, partial writes, and multiple responses in one read are supported.

The HEX validator accepts record types 00 (data), 01 (EOF), 02 (extended segment), 03 (start segment), 04 (extended linear), and 05 (start linear). It checks record lengths, hexadecimal digits, checksums, record-specific sizes, 32-bit address overflow, mandatory firmware data, and a final EOF with no following records. Files over 16 MiB are rejected.

All chunks being acknowledged confirms the host-side transfer only. Physical flash verification remains the responsibility of the overseer/bootloader procedure. The legacy acknowledgement format has no chunk sequence number or transfer CRC, so the overseer must not emit stale acknowledgements. A production revision should add sequence numbers, integrity protection, and an explicit final verification response.
