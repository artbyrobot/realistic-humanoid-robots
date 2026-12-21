# Preserved ESC hardware notes

These notes come from the original experimental `ESC code for robot.cpp`. They describe the intended target, not functionality implemented by the new host simulator.

## Original target

- MCU: **EFM8BB21F16G-C02M2E Busy Bee**, from a LANRC 45 A BLHeli_S ESC intended for 2–6 S LiPo packs.
- Datasheet: <https://www.silabs.com/documents/public/data-sheets/efm8bb2-datasheet.pdf> (pinout was noted as page 44 in the original document).
- Three-phase gate driver: **HGSEMI HD6288Q/TR-HG**.
- Driver product link recorded by the original author: <https://www.lcsc.com/product-detail/C54348660.html>.

## Recorded pin mapping

| MCU pin | Gate-driver signal |
| --- | --- |
| P1.0 | HIN1 |
| P1.1 | HIN2 |
| P1.2 | HIN3 |
| P1.3 | LIN1 |
| P1.4 | LIN2 |
| P1.5 | LIN3 |
| P0.4 | White communication-wire signal |

The original source contained commented-out EFM8 register initialization for digital/push-pull gates, P0.4 input, clock selection, Timer 2, and INT0. Those register writes were not active, and the old desktop executable was not a working MCU firmware image.

## Original control intent

The author wanted the ESC to remain relatively simple while a higher-level controller learned motion profiles over time. Startup and power restoration were intended to default to freewheel rather than unexpectedly applying full torque. Forward, reverse, brake, and fixed-distance nudge commands were sketched conceptually.

The original concept also proposed open-loop commutation without back-EMF or rotor feedback, with a higher-level controller inferring stalls from joint potentiometers. **That concept is not validated by this repository and should not be used for a household robot.** Open-loop commutation can lose synchronization and produce unpredictable torque. Physical hardware requires appropriate rotor feedback, current/thermal limits, protected gate timing, and independent safety systems.

## Current implementation boundary

The replacement code preserves the command ideas and safety goal of startup freewheel, but implements only:

- host-side command and frame parsing;
- a fixed-size bit queue;
- a discrete six-step output simulator; and
- a separate host-to-Arduino HEX transfer utility.

It does not program EFM8 registers, handle real interrupts, measure back EMF, control physical MOSFETs, or verify a physical firmware flash.
