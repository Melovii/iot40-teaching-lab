# Module 02 exercises - The board in KiCad

Module: [02-the-board-in-kicad](../modules/02-the-board-in-kicad/README.md). Answers for instructors and self-checking: [solutions/module-02.md](../solutions/module-02.md). Try each question first.

## Lab exercise: the PCB layout

The schematic is finished ([hardware/kicad](../hardware/kicad/README.md)). The PCB layout is **not** provided. It is your exercise: Update PCB from Schematic, place parts by function, route the load path, then the Kelvin sense pair and the ground. Follow the layout rules in the KiCad README and finish with a clean DRC.

## Easy

1. List the three ERC messages from slide 12, their usual causes and their fixes.
2. A divider of 27 kohm over 10 kohm is fed 12 V and the ESP32-S3 pin tolerates 3.3 V. Is it safe?

## Medium

3. A linear regulator drops 12 V to 3.3 V at 0.3 A. How much heat does it burn and what is its efficiency? What would a buck converter at about 90 % burn?
4. A 0.1 ohm shunt carries up to 1 A. How much power does it dissipate and what rating do you choose?
5. Why does the MOSFET gate need a pull-down on the schematic?

## Hard

6. Take the review checklist on slide 13 and review your own schematic. Write down one finding for each of the eight points.
7. Explain Kelvin sensing: why two thin sense traces from the shunt's own pads give a better reading than tapping the load trace.

## Checkpoint questions

- What is the difference between a symbol and a footprint?
- Why do pins on the ESP32-S3 boot-strapping list need care?
- What does a clean DRC prove, and what does it not?
