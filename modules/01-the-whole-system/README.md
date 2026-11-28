# Module 01 - The whole system

Every IoT system runs the same measure, decide, act cycle. This module follows it from a sensor to the AI layer and into Industry 4.0, using a small machinery-protection circuit as the running example.

Session 1. Slides: [01-the-whole-system-slides.pdf](01-the-whole-system-slides.pdf)

## Learning objectives

After this module you can:

1. Draw the measure, decide, act cycle, with feedback, for a given IoT application.
2. Name the five layers of an IoT stack and place a given technology in one.
3. Choose a radio (Wi-Fi, Bluetooth LE, Zigbee, LoRaWAN, cellular) for a use case from its range and power.
4. Tell a fixed rule, a statistical method, machine learning and deep learning apart, and say what each needs.
5. Calculate the output of a voltage divider and of a shunt with an amplifier, and explain how a MOSFET switches the load safely.

## Prerequisites

None. School-level electricity (voltage, current, resistance) helps.

## Estimated time

60 minutes in class, plus about 45 minutes for the lab and exercises.

## Materials in this module

| Type | File |
| ---- | ---- |
| Slides | [01-the-whole-system-slides.pdf](01-the-whole-system-slides.pdf) |
| Tinkercad circuit and sketch | [hardware/tinkercad/](../../hardware/tinkercad/README.md) |
| System architecture | [docs/architecture.md](../../docs/architecture.md) |

## What the session covers

| Time | Block | Slides |
| ---- | ----- | ------ |
| 0:00 - 0:15 | The cycle and Industry 4.0: thermostat example, IoT around you, Industry 1.0 to 5.0, digital twin, predictive maintenance | 5-9 |
| 0:15 - 0:35 | The IoT and AI stack: five layers, radios, four questions AI answers, from a rule to a neural network | 10-13 |
| 0:35 - 1:00 | The circuit, built live: divider, shunt and op-amp, MOSFET switch, where the AI fits, scaling up | 14-21 |

## Lab: the measurement and switching circuit in Tinkercad

Tinkercad uses an Arduino as a stand-in for the ESP32-S3 (5 V, 10-bit ADC).

1. Open the two example circuits, [resistive voltage divider](https://www.tinkercad.com/things/6fHcZoRe4Ya-resistive-voltage-divider) and [MOSFET DC motor control](https://www.tinkercad.com/things/7AkBIWZOshQ-mosfet-dc-motor-control), then copy and combine them in your own [Tinkercad Circuits](https://www.tinkercad.com/circuits) design.
2. Voltage: place a 12 V supply, a 27 kohm resistor (R1) and a 10 kohm resistor (R2) in series. Connect a multimeter across R2.
   Expected: about 3.24 V.
3. Current: put a 0.1 ohm shunt in the load path. Build an op-amp stage with gain 11 (feedback 10 kohm, ground resistor 1 kohm) across the shunt.
   Expected at 1 A: 100 mV across the shunt, 1.1 V at the op-amp output.
4. Connect the divider output to A0 and the op-amp output to A1 of the Arduino.
5. Switching: connect a logic-level N-channel MOSFET as a low-side switch for a DC motor. Add a gate resistor, a pull-down from the gate to ground and a flyback diode across the motor. Gate to D7.
6. Paste [hardware/tinkercad/sketch/src/main.cpp](../../hardware/tinkercad/sketch/src/main.cpp) into the code editor and start the simulation.
   Expected: the serial monitor prints volts, amps, watts and the load state about five times a second.
7. Raise the load until power passes 8 W, then lower it below 6 W. The load switches off at the upper limit and on again at the lower one.

The sketch compiles for an Arduino Uno. It has not been run in Tinkercad yet, so check the pin numbers against your build.

## Exercises

Easy:

1. A divider has R1 = 27 kohm and R2 = 10 kohm. What is Vout for Vin = 12 V? (About 3.24 V.)
2. Name the five layers of the IoT stack and give one example technology per layer.
3. A smart watch syncs to a phone. Which radio from the slide 11 table fits best, and why?

Medium:

4. A 0.1 ohm shunt carries 1 A. What voltage drops across it and how much power does it dissipate? With an op-amp gain of 11, what does the ADC see? (100 mV, 100 mW, 1.1 V.)
5. An RC low-pass uses 10 kohm and 100 nF. What is the cut-off frequency? (About 159 Hz.)
6. Why does the load use two power limits and not one?

Hard:

7. Pick an application of your own (smart home, health monitor, machine health). Fill in the five layers for it like slide 21, and say which part needs AI and which part a fixed rule can do.

Checkpoint questions:

- What is the difference between sensing and actuating?
- Why is a flyback diode needed when the load is a motor?
- Why can the protective cut not depend on the network?

## Common pitfalls

- Feeding more than the ADC's input range into a pin. Check the divider output at the maximum input voltage.
- Mixing up 5 V (Arduino in Tinkercad) and 3.3 V (ESP32-S3) logic levels.
- Leaving out the gate pull-down, so the load can switch on by itself.

## Further reading

- [Tinkercad Circuits](https://www.tinkercad.com/circuits)
- [MQTT getting started](https://mqtt.org/getting-started/)
- [Introduction to the Internet of Things](https://www.geeksforgeeks.org/computer-networks/introduction-to-internet-of-things-iot-set-1/) (GeeksforGeeks)
- [5-layer architecture of the Internet of Things](https://www.geeksforgeeks.org/computer-networks/5-layer-architecture-of-internet-of-things/) (GeeksforGeeks)
- [MOSFET: types, working principle and applications](https://www.geeksforgeeks.org/electronics-engineering/mosfet/) (GeeksforGeeks, introductory: check details against a datasheet)

## Used in

COM469 IoT Principles and COM473 IoT & Industry 4.0.
