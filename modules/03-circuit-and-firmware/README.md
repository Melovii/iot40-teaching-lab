# Module 03 - Circuit and firmware

How does a voltage become a number you can trust? This module covers sampling, ADC limits, error budget, filtering, calibration, the INA219, and the ESP32-S3 firmware that reads, filters and switches the load.

Session 3. Slides: [03-circuit-and-firmware-slides.pdf](03-circuit-and-firmware-slides.pdf)

## Learning objectives

After this module you can:

1. Explain Nyquist and aliasing, and why the analog filter comes before the ADC.
2. Tell ADC resolution from accuracy, and compute the step size for a given ADC.
3. Add up an error budget, worst case and root sum of squares, for a measurement chain.
4. Calibrate a sensor with a straight-line fit, verify it at a point not used for the fit, and report bias, repeatability and maximum error.
5. Read the INA219 over I2C and convert raw registers to volts, amps and watts.
6. Describe a fail-safe firmware loop and compute its worst-case cut time.

## Prerequisites

[Module 01](../01-the-whole-system/README.md) and [Module 02](../02-the-board-in-kicad/README.md).

## Estimated time

60 minutes in class, plus about 2 hours for the lab.

## Materials in this module

| Type | File |
| ---- | ---- |
| Slides | [03-circuit-and-firmware-slides.pdf](03-circuit-and-firmware-slides.pdf) |
| Firmware | [firmware/](../../firmware/README.md) |
| Tinkercad sketch | [hardware/tinkercad/](../../hardware/tinkercad/README.md) |

## What the session covers

| Topic | Slides |
| ----- | ------ |
| Where EEE courses meet firmware, what the ESP32-S3 gives you, requirements | 2-4 |
| Sampling, ADC reality, error budget, filtering, calibration | 5-9 |
| The INA219: registers, code, I2C in practice, other current sensors | 10-13 |
| Firmware architecture, timing budget, control logic, fail-safe design, power budget | 14-18 |
| Testing, the numbers to report | 19-20 |

## Lab: build, test and read the firmware

1. Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html) and clone this repository.
2. Run the control-logic tests, no board needed:
   ```bash
   cd firmware
   pio test -e native
   ```
   Expected: `8 test cases: 8 succeeded`.
3. Create your settings and build:
   ```bash
   cp include/secrets.example.h include/secrets.h   # edit with your Wi-Fi and broker
   pio run -e esp32-s3
   ```
   Expected: `SUCCESS`. The first build downloads the toolchain and takes a few minutes.
4. Read [control.h](../../firmware/include/control.h) and match each rule to the fail-safe table on slide 17.
5. With the hardware: flash (`pio run -e esp32-s3 -t upload`) and watch the board (`pio device monitor`).
6. Calibrate: set known resistor loads, compare the multimeter with the reading at three or more points, fit a line (gain and offset), and check it at a point you did not use for the fit.
7. Inject faults, one at a time: unplug the sensor, go over the power limit, turn off Wi-Fi. Check the load goes off each time.

Steps 5 to 7 need the board and are not yet verified on hardware. The firmware compiles and its logic is unit-tested.

## Exercises

Easy:

1. What is the step of a 12-bit ADC with a 3.3 V reference? What about a 10-bit ADC with 5 V? (About 0.81 mV, about 4.88 mV.)
2. With 16 samples averaged, by what factor does random noise drop? (4, the square root of 16.)

Medium:

3. Compute the INA219 calibration value for a 0.1 ohm shunt and a 200 uA current step. (0.04096 / (0.0002 x 0.1) = 2048.)
4. Reproduce the error budget on slide 7: 1 % divider resistors (0.73 x 2 %), 1 % shunt, 1 mV op-amp offset on 100 mV, and 50 ppm per degree over 40 degrees. (Worst case about 3.7 %, root sum of squares about 2.0 %.)
5. The filter window grows from 16 to 32 samples at 100 Hz. Recompute the local cut time: 10 ms sample, filter lag of half the window, 100 ms decision loop. Does it still meet 200 ms? (10 + 160 + 100 = 270 ms. No.)

Hard:

6. A node wakes once a minute for 2 seconds at 100 mA and sleeps at 20 uA the rest of the time. What is the average current and how long does a 2000 mAh battery last? (About 3.35 mA, about 596 hours, about 25 days.)
7. Add a median filter to the firmware to remove single-sample spikes, and write a unit test for it in `firmware/test/`.

Checkpoint questions:

- Why is resolution not the same as accuracy?
- Why is the shunt value a compromise between signal and loss?
- What must the firmware do when the sensor stops answering?
- Why sample fast and publish slowly?

## Common pitfalls

- INA219 shows no answer: wrong address, or SDA and SCL swapped. Run an address scan.
- Readings that start fine then turn to garbage: weak pull-ups or long wires. Slow the bus to 100 kHz.
- Wrong values: recompute the calibration register for your shunt and current step.
- Random hangs: no timeout in the code. The firmware sets a 50 ms I2C timeout and a watchdog.
- Testing calibration on the same points used to fit it.

## Further reading

- [PlatformIO: ESP32-S3-DevKitC-1 board](https://docs.platformio.org/en/latest/boards/espressif32/esp32-s3-devkitc-1.html)
- [PlatformIO installation](https://docs.platformio.org/en/latest/core/installation/index.html)
- [Nyquist sampling theorem](https://www.geeksforgeeks.org/electronics-engineering/nyquist-sampling-theorem/) (GeeksforGeeks)
- [Aliasing effect](https://www.geeksforgeeks.org/electronics-engineering/aliasing-effect/) (GeeksforGeeks)
- [I2C communication protocol](https://www.geeksforgeeks.org/computer-organization-architecture/i2c-communication-protocol/) (GeeksforGeeks)

## Used in

COM469 IoT Principles and COM473 IoT & Industry 4.0.
