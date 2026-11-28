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
| Target schematic | [hardware/kicad/](../../hardware/kicad/README.md) |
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

Use KiCad 9 ([documentation](https://docs.kicad.org/9.0/en/eeschema/eeschema.html)). Menu names are similar in KiCad 7 and 8.

1. Create a new project named `energy-monitor` and open the Schematic Editor.
2. Split the design into sheets: power, MCU, sensing, load driver.
3. Sensing sheet: draw the divider (27 kohm over 10 kohm), the 0.1 ohm shunt and the INA219 with 4.7 kohm pull-ups on SDA and SCL. Name the nets and add a 100 nF capacitor on the chip supply.
4. Load driver sheet: draw the MOSFET, a gate resistor, a 10 kohm gate pull-down and a flyback diode across the load.
5. Power sheet: draw the 12 V input connector, a fuse, the regulator to 3.3 V and a 100 nF capacitor at every supply pin.
6. Annotate the parts (Tools, Annotate Schematic) and add values.
7. Run ERC (Inspect, Electrical Rules Checker).
   Expected on a first run: messages such as "Pin not connected" and "Power input not driven".
8. Fix each message: wire the pin or add a no-connect flag, and add a power flag on a supply that comes in through a connector.
9. Assign footprints to every symbol and check each against its datasheet.
10. Open the PCB Editor and update it from the schematic. Place parts by function, route the load path, then the Kelvin sense pair and the ground.
11. Run DRC (Inspect, Design Rules Checker) and view the board in the 3D viewer.

Add your finished project to [hardware/kicad/](../../hardware/kicad/README.md) with PDF exports, and no backup files.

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
