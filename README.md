# IoT 4.0 course

Open teaching material for two Internet of Things courses at Istanbul Aydin University: **COM469 Internet of Things (IoT) Principles** and **COM473 Internet of Things & Industry 4.0**. It is organised in four modules. Each module has slides, a step-by-step lab, graded exercises with answer keys and working parts (circuits, firmware, dashboard, models) that students can read, run and reuse.

The example that runs through the modules is a **machinery protection system**: it measures the voltage and current of a low-voltage DC load, publishes the readings over MQTT, flags abnormal behaviour with anomaly detection and switches the load off when a limit is exceeded.

This is an upgrade of my earlier hardware project, a machinery protection system that was built and run on real hardware. The firmware, models and dashboard in this repository are written for teaching and have not been run on that hardware yet.

## Who this is for

- Students of COM469 and COM473: follow the modules in order.
- Anyone learning embedded IoT, KiCad schematic design or sensor anomaly detection.

## System overview

```mermaid
flowchart LR
    S[Sensors: INA219, voltage divider] --> E[ESP32-S3: filter, decide]
    E -->|MQTT| B[Mosquitto broker]
    B --> D[Node-RED dashboard]
    B --> M[Anomaly model]
    D -->|command request| B
    B -->|cmd/load| E
    E --> L[MOSFET switches the load]
```

## Modules

| Module                                                              | Session | Topic                                                            | Slides                                                                   | Code or design                                             |
| ------------------------------------------------------------------- | ------- | ---------------------------------------------------------------- | ------------------------------------------------------------------------ | ---------------------------------------------------------- |
| [01 The whole system](modules/01-the-whole-system/README.md)         | 1       | Measure, decide, act. IoT stack, AI, Industry 4.0, the circuit   | [PDF](modules/01-the-whole-system/01-the-whole-system-slides.pdf)         | [Tinkercad sketch](hardware/tinkercad/README.md)            |
| [02 The board in KiCad](modules/02-the-board-in-kicad/README.md)     | 2       | Schematic design, review, PCB layout rules, ERC and DRC          | [PDF](modules/02-the-board-in-kicad/02-the-board-in-kicad-slides.pdf)     | [KiCad schematic](hardware/kicad/README.md)                 |
| [03 Circuit and firmware](modules/03-circuit-and-firmware/README.md) | 3       | ADC, filtering, calibration, INA219, fail-safe ESP32-S3 firmware | [PDF](modules/03-circuit-and-firmware/03-circuit-and-firmware-slides.pdf) | [Firmware](firmware/README.md)                              |
| [04 End-to-end IoT](modules/04-end-to-end-iot/README.md)             | 4       | MQTT, dashboard, anomaly detection, security                     | [PDF](modules/04-end-to-end-iot/04-end-to-end-iot-slides.pdf)             | [Dashboard](dashboard/README.md), [models](models/README.md) |

Both courses use all four modules. The course weeks they cover are in [docs/course-map.md](docs/course-map.md).

## Quick start

Build the firmware and run its tests (about 5 minutes the first time, no board needed):

```bash
git clone https://github.com/Melovii/iot40-teaching-lab.git
pip install platformio
cd iot40-teaching-lab/firmware
pio test -e native
cp include/secrets.example.h include/secrets.h
pio run -e esp32-s3
```

Run the anomaly detectors on the synthetic data (Python 3.10 or newer):

```bash
cd models
python -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
python generate_synthetic_data.py && python evaluate.py
```

## Repository structure

```
modules/     one folder per module: README with lab, slides PDF
exercises/   graded exercises and checkpoint questions, one sheet per module
solutions/   answer keys for the exercises (kept apart, so they can be withheld)
docs/        course map, architecture, MQTT topics, safety and limits
hardware/    Tinkercad sketch, KiCad schematic
firmware/    ESP32-S3 firmware (PlatformIO), unit tests
dashboard/   Mosquitto configs and Node-RED flow
models/      z-score and isolation forest, synthetic data, tests
```

## Hardware

ESP32-S3 development board, INA219 current and voltage sensor with a 0.1 ohm shunt, a logic-level N-channel MOSFET with gate resistor, pull-down and flyback diode, a DC supply of 12 V or less with a resistive or small motor load, and a multimeter. Software: PlatformIO, KiCad, Tinkercad Circuits (browser), Mosquitto, Node-RED, Python 3.10 or newer.

## Status and results

| Part                                         | Status                                                                                                                                                                                                                                            |
| -------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Slides, labs, exercises for modules 01 to 04 | written                                                                                                                                                                                                                                           |
| Firmware                                     | builds with `pio run`, 8 control-logic unit tests pass, not yet run on hardware                                                                                                                                                                 |
| Models                                       | run and tested on synthetic data only                                                                                                                                                                                                             |
| Dashboard and broker config                  | written, not yet run end to end                                                                                                                                                                                                                   |
| Tinkercad circuits                           | [divider](https://www.tinkercad.com/things/6fHcZoRe4Ya-resistive-voltage-divider) and [MOSFET motor control](https://www.tinkercad.com/things/7AkBIWZOshQ-mosfet-dc-motor-control) published. The Arduino sketch compiles, not yet run in Tinkercad |
| KiCad schematic                              | [complete](hardware/kicad/README.md), 0 ERC errors in KiCad 10.0.1. PCB layout not done (module 02 exercise)                                                                                                                                       |
| Bench measurements                           | none recorded                                                                                                                                                                                                                                     |

Anomaly-detection results so far come from a **simulation**, not from real equipment. On the synthetic test data (12 injected faults, 2.5 hours), the rolling z-score caught 8 of 12 faults with no false alarms, and the isolation forest caught 12 of 12 with 0.8 false alarms per hour. Details and the exact method: [models/README.md](models/README.md).

## Scope and limits

- Low-voltage DC only (12 V or less, no mains).
- Faults are injected on a bench, not collected from real equipment.
- Boards are designed in KiCad and never fabricated.

## Configuration and secrets

Wi-Fi names, passwords and broker addresses never go in the repository. Copy [firmware/include/secrets.example.h](firmware/include/secrets.example.h) to `secrets.h` locally. It is listed in `.gitignore`.

## License

- Code (firmware, scripts, models): MIT, see [LICENSE](LICENSE).
- Slides, documentation and exercises: CC BY 4.0, see [LICENSE-CONTENT](LICENSE-CONTENT).
- Third-party images and tools: see [CREDITS.md](CREDITS.md).

## Authors

[melovi](https://github.com/Melovii) (author) and [vroosh](https://github.com/veryvroosh) (contributor).

## Questions and contributions

Open an Issue for questions, mistakes or suggestions. See [CONTRIBUTING.md](CONTRIBUTING.md) to send a fix.
