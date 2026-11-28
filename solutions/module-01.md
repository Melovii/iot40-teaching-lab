# Module 01 solutions

Questions: [exercises/module-01.md](../exercises/module-01.md)

## Easy

1. Vout = Vin x R2 / (R1 + R2) = 12 x 10 / 37 = **3.24 V**.
2. The five layers used in this course: **Sense** (INA219 or a voltage divider), **Connect** (Wi-Fi carrying MQTT), **Store** (CSV, SQLite or InfluxDB), **Analyse** (rolling z-score, isolation forest), **Act** (MOSFET switching the load, dashboard alert). Any sensible technology in the right layer is fine.
3. **Bluetooth LE.** The phone is a few metres away, so range is not a problem, and a watch battery needs the low power. Wi-Fi uses too much power. LoRaWAN, Zigbee and cellular are for other jobs and a phone does not speak them.

## Medium

4. V = I x R = 1 x 0.1 = **100 mV**. P = I squared x R = 1 x 0.1 = **0.1 W**. Gain 11 gives 100 mV x 11 = **1.1 V** at the ADC.
5. fc = 1 / (2 x pi x R x C) = 1 / (2 x pi x 10 000 x 100e-9) = **about 159 Hz**.
6. With one limit, a load sitting near it would switch off, the power would fall, it would switch on again, and so on, chattering. Two limits (hysteresis) fix this: the load goes off at the upper limit (8 W) and comes back only below the lower one (6 W), so one event gives one switching action.

## Hard

7. Open question. A sample answer for machine health (slide 21):

   | Layer | Content |
   | ----- | ------- |
   | Sense | motor current and temperature |
   | Connect | Wi-Fi / MQTT |
   | Store | time-series history |
   | Analyse | anomaly detection |
   | Act | stop the motor |

   A **fixed rule** is enough for the hard limit (current above the rated maximum: stop). **AI** is needed for what has no clear threshold, such as a slow change in the current pattern that points to a worn bearing. Give credit when the student fills all five layers and puts the safety cut in the rule, not in the model.

## Checkpoint questions

- **Sensing and actuating:** sensing turns a physical quantity into a signal the system can read. Actuating takes a decision and changes something in the physical world (switch a load, move a motor).
- **Flyback diode:** a motor is an inductor. When the MOSFET opens, the current cannot stop at once and the inductor produces a voltage spike (V = L x di/dt) that can destroy the MOSFET. The diode gives that current a path to circulate.
- **Cut and the network:** the network can be down, slow or attacked, and the model can be wrong or not running. A protective cut that waits for any of them is not protection. It runs on the board and works with the network down ([docs/safety-and-limits.md](../docs/safety-and-limits.md)).
