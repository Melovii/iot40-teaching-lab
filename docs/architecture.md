# Architecture

The example system used across the modules: a machinery protection system. It measures voltage and current of a low-voltage DC load, filters and decides on the board, sends readings over MQTT, flags abnormal behaviour with anomaly detection, and switches the load off when a limit is exceeded.

```mermaid
flowchart LR
    S[Sensors: INA219, voltage divider] --> E[ESP32-S3: filter, decide]
    E -->|MQTT publish| B[Mosquitto broker]
    B --> D[Node-RED dashboard]
    B --> M[Anomaly model on the laptop]
    D -->|command request| B
    B -->|cmd/load| E
    E --> L[MOSFET switches the load]
```

## Blocks

| Block | Role | Where in this repo |
| ----- | ---- | ------------------ |
| Sense circuit | Divider for voltage, shunt and op-amp for current, INA219 over I2C | [hardware/tinkercad](../hardware/tinkercad/README.md), [module 02](../modules/02-the-board-in-kicad/README.md) |
| Load switch | Logic-level MOSFET with gate resistor, pull-down and flyback diode | [module 03](../modules/03-circuit-and-firmware/README.md) |
| Power | 12 V input, protection, regulator to 3.3 V | [module 02](../modules/02-the-board-in-kicad/README.md) |
| Firmware | Sample, filter, decide, publish, obey commands | [firmware](../firmware/README.md) |
| Broker | MQTT message routing (Mosquitto) | [dashboard](../dashboard/README.md) |
| Dashboard | Node-RED charts, gauge, alerts, load request | [dashboard](../dashboard/README.md) |
| Model | Rolling z-score and isolation forest | [models](../models/README.md) |

## Layers

| Layer | In this project |
| ----- | --------------- |
| Sense | Voltage and current of a DC load |
| Connect | Wi-Fi carrying MQTT |
| Store | Mosquitto routes messages and keeps no history. Module 04 compares storage options (CSV, SQLite, InfluxDB). The synthetic dataset is a CSV file |
| Analyse | z-score on the board, isolation forest on the laptop |
| Act | Alert on the dashboard, MOSFET switches the load |

## Data flow

1. The INA219 measures the load voltage and current.
2. The ESP32-S3 samples at 100 Hz, filters with a 16-sample moving average and computes power.
3. Once a second it publishes a measurement to the broker.
4. The dashboard and the model subscribe to it.
5. A limit or the model raises an alert. A command goes back on the command topic.
6. The board checks the request against its own limits and switches the MOSFET.

## Where decisions run

The protective cut runs on the board and works with the network down. The model adds alerts and can advise, but it does not act alone. A dashboard command is only a request.

## Design choices

- The built-in ADC of the ESP32-S3 is 12-bit but noisy and not linear, so a dedicated sensor chip (INA219) is used for current.
- MQTT suits constrained devices: small messages, one sender and many listeners, and a broker so the parts stay decoupled.
- A dev board on sockets keeps the PCB simple. A bare module would need its own reset and boot circuit, USB, decoupling and antenna keep-out.
