# KiCad design

The target schematic for the energy monitor, used to teach module 02. Boards in this course are designed and checked only. They are never fabricated.

Status: the KiCad project files are not in the repository yet. This page defines what the schematic contains, so the project can be drawn (module 02, lab) and added here.

## Schematic sheets

| Sheet | Contents |
| ----- | -------- |
| Power | 12 V input connector, fuse, reverse-polarity protection, regulator to 3.3 V, 100 nF decoupling at every supply pin |
| MCU | ESP32-S3 dev board on headers, reset and boot buttons, only the pins in use connected |
| Sensing | Voltage divider (27 kohm / 10 kohm), shunt resistor (0.1 ohm), INA219 on I2C with 4.7 kohm pull-ups, address 0x40 |
| Load driver | Logic-level N-channel MOSFET, gate resistor, 10 kohm gate pull-down, flyback diode across the load |
| Connectors and test | Screw terminals for supply and load, TVS diode, test points (3.3 V, GND, SDA, SCL, gate, sense), serial header, status LED, load jumper |

## Layout rules to follow

- Group parts by function and keep the high-current path short.
- About 0.3 mm of trace carries 1 A at a 10 degree rise (IPC-2221 estimate). Go wider when you can.
- 100 nF capacitor right at each supply pin, shortest path to ground.
- Kelvin sensing: two thin sense traces from the shunt's own pads to the INA219.
- Load return current stays out of the sense path. The sensing ground joins at one point.
- Antenna keep-out: no copper, parts or ground plane under the antenna, antenna at the board edge.
- Connectors on the board edge.

## Checks

Run ERC on the schematic and DRC on the board. A clean result means the design follows the rules set. It does not mean it works.

## Files

When the project is added, keep it in this folder, with PDF exports of the schematic and the board next to it, and no backup files (they are listed in `.gitignore`).
