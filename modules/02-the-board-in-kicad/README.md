# Module 02 - The board in KiCad

How does a circuit become the design document of an IoT product? This module teaches KiCad: a clear schematic, a proper review, and the PCB layout rules that follow from it. Boards are designed and checked, never fabricated.

Session 2. Slides: [02-the-board-in-kicad-slides.pdf](02-the-board-in-kicad-slides.pdf)

## Learning objectives

After this module you can:

1. Name the six blocks of an IoT schematic (power, microcontroller, sensing, actuation, connectors and protection, debug and test).
2. Tell a symbol, a footprint and a 3D model apart.
3. Draw a small schematic in KiCad, and run ERC until it is clean or every message is explained.
4. Check the ratings of a divider, shunt, op-amp and filter on the schematic.
5. Apply the layout rules (placement, trace width, decoupling, return path, antenna keep-out, Kelvin sensing) and run DRC.
6. Explain why a clean ERC or DRC is not proof that a board works.

## Prerequisites

[Module 01](../01-the-whole-system/README.md), or basic circuit analysis (dividers, Ohm's law, MOSFETs).

## Estimated time

60 minutes in class, plus about 90 minutes for the lab and exercises.

## Materials in this module

| Type | File |
| ---- | ---- |
| Slides | [02-the-board-in-kicad-slides.pdf](02-the-board-in-kicad-slides.pdf) |
| Finished schematic (ERC clean) and PDF | [hardware/kicad/](../../hardware/kicad/README.md) |
| Docs | [KiCad documentation](https://docs.kicad.org/) |

## What the session covers

| Topic | Slides |
| ----- | ------ |
| Your EEE courses on an IoT board, why the schematic matters, the parts of an IoT schematic | 2-4 |
| Symbol, footprint, 3D model. Nets, labels, readable schematics | 5-6 |
| Power first, the MCU pin plan, the INA219 on I2C, the analog block ratings | 7-10 |
| Protection, design for test, ERC, the review checklist | 11-13 |
| Schematic to PCB: Kelvin sensing, layout rules, DRC and the 3D view | 14-16 |

## Lab: from an empty project to a clean ERC

You will draw the sensing and load-driver part of the energy monitor, then compare it with the finished schematic in [hardware/kicad/](../../hardware/kicad/README.md). Open that one first and look at it: it is the target.

### Before you start (new to KiCad)

1. Install KiCad 10 from [kicad.org](https://www.kicad.org/). The finished project needs KiCad 10.
2. Start KiCad, then File, New Project. Name it `my-energy-monitor`. KiCad makes a project file and a schematic file.
3. Double-click the schematic to open the Schematic Editor.
4. Keys you will use most. Hover over the sheet and press:

| Key | What it does |
| --- | ------------ |
| A | Add a symbol (search by name, press Enter, click to place) |
| P | Add a power symbol (GND, +3V3, +12V) |
| W | Draw a wire (click the start, click the end) |
| L | Add a net label (same name means same connection) |
| Q | Add a no-connect flag |
| R | Rotate the part under the cursor |
| M | Move it |
| E | Edit its value, reference and footprint |

5. Symbols used in this design, with the name to type after pressing A:

| Part | Search for |
| ---- | ---------- |
| Resistor, capacitor | `Device:R`, `Device:C` |
| Schottky diode | `Device:D_Schottky` |
| Fuse, TVS diode, LED | `Device:Fuse`, `Device:D_TVS`, `Device:LED` |
| Screw terminal | `Connector:Screw_Terminal_01x02` |
| Pin header (6 pins) | `Connector_Generic:Conn_01x06` |
| Test point | `Connector:TestPoint` |
| 3.3 V regulator | `Regulator_Linear:AMS1117-3.3` |
| Current monitor | `Sensor_Energy:INA219AxD` |
| MOSFET | `Transistor_FET:AO3400A` |
| Power symbols | `power:GND`, `power:+3V3`, `power:+12V`, `power:PWR_FLAG` |

### Steps

1. Sensing block: draw the divider (27 kohm over 10 kohm), the 0.1 ohm shunt and the INA219. Put 4.7 kohm pull-ups on SDA and SCL and tie A0 and A1 to GND. Add a 100 nF capacitor on the chip supply. Name the nets with labels (`SDA`, `SCL`, `LOAD_V`, `VSENSE`).
2. Load driver block: draw the MOSFET, a 100 ohm gate resistor, a 10 kohm gate pull-down to ground and a flyback diode across the load terminal.
3. Power block: draw the 12 V input terminal, the fuse, a series diode, the regulator to 3.3 V and a 100 nF capacitor at every supply pin.
4. Annotate the parts: Tools, Annotate Schematic. Then add values (press E on a part).
5. Run ERC: Inspect, Electrical Rules Checker, then Run.
   Expected on a first run: messages such as "Pin not connected" and "Power input not driven".
6. Fix each message. Wire the pin or add a no-connect flag. Put a power flag (`power:PWR_FLAG`) on a supply that comes in through a connector.
7. Assign footprints: Tools, Assign Footprints. Check every footprint against its datasheet.
8. Compare your schematic with [energy-monitor.kicad_sch](../../hardware/kicad/energy-monitor.kicad_sch). Note each difference and decide who is right.
9. PCB exercise, using the finished project: open the PCB Editor, Tools, Update PCB from Schematic. Place parts by function, route the load path, then the Kelvin sense pair and the ground.
10. Run DRC (Inspect, Design Rules Checker) and look at the board in the 3D viewer (View, 3D Viewer).

The finished schematic has 0 ERC errors and 0 warnings in KiCad 10.0.1 ([erc-report.txt](../../hardware/kicad/erc-report.txt)). The PCB layout is not provided. It is the exercise.

## Exercises

Easy:

1. List the three ERC messages from slide 12, their usual causes and their fixes.
2. A divider of 27 kohm over 10 kohm is fed 12 V and the ESP32-S3 pin tolerates 3.3 V. Is it safe? (Yes: 3.24 V.)

Medium:

3. A linear regulator drops 12 V to 3.3 V at 0.3 A. How much heat does it burn and what is its efficiency? (2.61 W, about 27 %. A buck converter at about 90 % would burn about 0.1 W.)
4. A 0.1 ohm shunt carries up to 1 A. How much power does it dissipate and what rating do you choose? (0.1 W, choose 0.5 W or more.)
5. Why does the MOSFET gate need a pull-down on the schematic?

Hard:

6. Take the review checklist on slide 13 and review your own schematic. Write down one finding for each of the eight points.
7. Explain Kelvin sensing: why two thin sense traces from the shunt's own pads give a better reading than tapping the load trace.

Checkpoint questions:

- What is the difference between a symbol and a footprint?
- Why do pins on the ESP32-S3 boot-strapping list need care?
- What does a clean DRC prove, and what does it not?

## Common pitfalls

- A supply that comes in through a connector with no power flag, so ERC reports "Power input not driven".
- A footprint that does not match the datasheet pad layout.
- Using a boot-strapping pin for the I2C bus or the gate, or loading GPIO 0.
- Copper under the antenna.

## Further reading

- [KiCad Schematic Editor documentation](https://docs.kicad.org/9.0/en/eeschema/eeschema.html)
- [KiCad PCB Editor documentation](https://docs.kicad.org/9.0/en/pcbnew/pcbnew.html)

## Used in

COM469 IoT Principles and COM473 IoT & Industry 4.0.
