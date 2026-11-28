# Module 02 solutions

Questions: [exercises/module-02.md](../exercises/module-02.md)

## Lab exercise: the PCB layout

There is no single correct layout. Check these points:

- Update PCB from Schematic ran with no errors and all footprints are placed.
- Parts are grouped by function: power, sensing, switching, MCU.
- The load path (12 V in, shunt, MOSFET, load) is short and uses wide traces.
- The shunt has a **Kelvin pair**: two thin sense traces, each from its own pad of the shunt, routed together to the sense input (see question 7).
- Ground is a solid plane or a well-connected return, with the load return kept apart from the sense ground until they meet.
- No copper under the ESP32-S3 antenna.
- The checks in [hardware/kicad/README.md](../hardware/kicad/README.md) pass and DRC reports no errors.

## Easy

1. The three messages from slide 12:

   | ERC message | Usual cause | Fix |
   | ----------- | ----------- | --- |
   | Pin not connected | A pin you forgot, or one you do not use | Wire it, or add a no-connect flag |
   | Power input not driven | The supply comes in through a connector | Add a power flag on that net |
   | Two outputs connected | A wiring mistake | Find the two and remove one |

2. Vout = 12 x 10 / 37 = 3.24 V, below 3.3 V, so **yes at 12 V**. The margin is small: the output reaches 3.3 V at a supply of about 12.2 V. A good answer adds that the supply tolerance and the pin's absolute maximum rating (from the datasheet) must be checked, and that the divider tolerance matters.

## Medium

3. Heat = (12 - 3.3) x 0.3 = **2.61 W**. Output power = 3.3 x 0.3 = 0.99 W, input power = 12 x 0.3 = 3.6 W, efficiency = 0.99 / 3.6 = **about 27 %**. A buck at 90 % takes 0.99 / 0.9 = 1.1 W in and burns about **0.11 W**, which is why the linear regulator needs a heatsink or a different design at this input voltage.
4. P = I squared x R = 1 x 0.1 = **0.1 W**. Choose **0.5 W or more** (a 1 W part is also fine) so it runs far below its rating and does not drift from self-heating.
5. At reset and during boot, the ESP32-S3 pin is high-impedance and the gate would float. A floating gate can pick up charge and switch the load on by itself. A pull-down to ground holds the MOSFET off until the firmware drives the pin.

## Hard

6. Open question. The eight points are footprints, pin types, power, inputs defined, ratings, bus and gate, test and BOM, and firmware. Example findings (a student's own will differ, and it is fine to write "no problem found, checked X"):

   | Point | Example finding |
   | ----- | --------------- |
   | Footprints | Shunt footprint compared with the datasheet pad drawing: matches. |
   | Pin types | GPIO chosen for the MOSFET gate is not a boot-strapping pin. |
   | Power | Every supply pin of the INA219 has a decoupling capacitor. |
   | Inputs defined | Enable pin of the regulator tied to its input, not floating. |
   | Ratings | Shunt rated 0.5 W for 0.1 W of dissipation. |
   | Bus and gate | I2C pull-ups present on SDA and SCL, gate pull-down present. |
   | Test and BOM | Test points added on 3.3 V, GND and the sense nets, part numbers filled. |
   | Firmware | GPIO numbers in the schematic match [firmware/include/config.h](../firmware/include/config.h). |

7. The load current flows through the load trace and creates a voltage drop along the copper, plus the resistance of the solder joints. If you tap the load trace, you measure the shunt **plus** that extra resistance, and the error is large compared with a 0.1 ohm shunt. Thin sense traces from the shunt's own pads carry almost no current, so they pick up almost no drop. They report the voltage across the resistor only.

## Checkpoint questions

- **Symbol and footprint:** the symbol is the schematic drawing and pin names (what it does). The footprint is the copper pad layout on the board (what it physically is). They are linked, and a wrong footprint gives a board that cannot be assembled.
- **Boot-strapping pins:** the chip reads their level at reset to choose its boot mode. If a circuit forces the wrong level at that moment (an I2C pull-up, a gate pull-down, a connected load), the chip may boot in the wrong mode or not at all.
- **Clean DRC:** it proves the layout obeys the rules you set (clearance, width, no unconnected nets from the schematic). It does **not** prove the design works: wrong parts, a footprint that does not match the datasheet, a bad schematic, noise or EMC are not checked.
