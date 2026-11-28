# Firmware

ESP32-S3 firmware for the energy monitor. It reads voltage and current from an INA219 over I2C, filters the readings, decides whether the load is within its limits, publishes measurements over MQTT and obeys requests to switch the MOSFET. Used in [module 03](../modules/03-circuit-and-firmware/README.md).

## Status

| Check                   | Result                                                                  |
| ----------------------- | ----------------------------------------------------------------------- |
| `pio run -e esp32-s3` | builds, 45 kB RAM and 722 kB flash used (checked with PlatformIO 6.2.0) |
| `pio test -e native`  | 8 unit tests of the control logic pass                                  |
| Run on hardware         | not yet                                                                 |

## Quick start

1. Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html).
2. `cd firmware`
3. `cp include/secrets.example.h include/secrets.h`, then edit it with your Wi-Fi and broker details. `secrets.h` is ignored by git. Never commit it.
4. Build: `pio run -e esp32-s3`
5. Flash and watch: `pio run -e esp32-s3 -t upload` then `pio device monitor`
6. Run the tests (no board needed): `pio test -e native`

Versions are pinned in [platformio.ini](platformio.ini): espressif32 6.9.0 and PubSubClient 2.8.

## Loop

```
sample (10 ms) -> filter (16 samples) -> decide (100 ms) -> publish (1 s) -> obey commands
```

The loop is a non-blocking scheduler on `millis()`. A watchdog resets the board if the loop hangs, and a reset boots into the safe state.

## Safe defaults

- The load is off at boot and stays off until a valid `on` command arrives.
- The load goes off at once if the sensor stops answering or a reading is out of range.
- The load goes off at once at or above the high power limit. The cut never waits.
- The overload alert clears only when power falls to the low limit (hysteresis).
- An `on` command is refused while the sensor is bad, while overloaded, or before the minimum off time.
- The protective cut runs on the board and does not depend on Wi-Fi or the broker.

## Settings

All in [include/config.h](include/config.h): pins, INA219 address and calibration, timing, power limits and topic names. The limits (8 W cut, 6 W clear) are example values for a 12 V, 1 A bench load. Set your own.

## Pins (defaults)

| Function        | Pin    |
| --------------- | ------ |
| I2C data (SDA)  | GPIO 8 |
| I2C clock (SCL) | GPIO 9 |
| MOSFET gate     | GPIO 4 |

These are this project's choice for an ESP32-S3-DevKitC-1. Check your board's pin table and avoid the strapping pins GPIO 0, 3, 45 and 46.

## Files

| File                                                | Purpose                                        |
| --------------------------------------------------- | ---------------------------------------------- |
| [src/main.cpp](src/main.cpp)                         | Scheduler, MQTT, wiring of everything          |
| [src/ina219.h](src/ina219.h)                         | INA219 driver, raw registers to volts and amps |
| [include/control.h](include/control.h)               | Protective logic, no hardware access           |
| [include/moving_average.h](include/moving_average.h) | Moving average filter                          |
| [include/config.h](include/config.h)                 | Settings                                       |
| [test/](test/)                                       | Unit tests that run on your computer           |

MQTT topics and the message format: [../docs/mqtt-topics.md](../docs/mqtt-topics.md).

## Limits

- Not yet run on hardware. Pin choices, calibration and limits need checking on a real board.
- MQTT runs without TLS (port 1883). See the secure broker setup in [../dashboard/](../dashboard/README.md).
