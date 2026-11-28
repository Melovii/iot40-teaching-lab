# Module 04 - End-to-end IoT

How does a current become a decision? This module follows a reading from the ESP32 over MQTT to a dashboard, then adds anomaly detection and the reliability and security that a real system needs.

Session 4. Slides: [04-end-to-end-iot-slides.pdf](04-end-to-end-iot-slides.pdf)

## Learning objectives

After this module you can:

1. Design MQTT topics and a payload, and choose QoS, retained messages and last will for each.
2. Secure a Mosquitto broker with logins, TLS and an access list.
3. Build a Node-RED dashboard from MQTT topics.
4. Compute window features, and implement a rolling z-score detector and an isolation forest.
5. Choose a detector threshold using the false-alarm maths, and evaluate with recall, precision, false alarms per hour and detection delay.
6. Explain why the board protects and the model only advises, and what the project does not prove.

## Prerequisites

[Module 03](../03-circuit-and-firmware/README.md). Python basics help.

## Estimated time

60 minutes in class, plus about 2 hours for the lab.

## Materials in this module

| Type | File |
| ---- | ---- |
| Slides | [04-end-to-end-iot-slides.pdf](04-end-to-end-iot-slides.pdf) |
| MQTT topics | [docs/mqtt-topics.md](../../docs/mqtt-topics.md) |
| Broker and dashboard | [dashboard/](../../dashboard/README.md) |
| Models and synthetic data | [models/](../../models/README.md) |
| Safety and limits | [docs/safety-and-limits.md](../../docs/safety-and-limits.md) |

## What the session covers

| Topic | Slides |
| ----- | ------ |
| MQTT, topic and payload design, the network stack, QoS, retained, last will | 2-5 |
| Securing the broker, storage, Node-RED | 6-8 |
| Features, two detectors, threshold maths, metrics, fault injection | 9-13 |
| The board protects, edge or cloud, reproducibility, what is not proven | 14-17 |

## Lab: broker, dashboard and detectors

1. Start the broker for the first lab (local only):
   ```bash
   mosquitto -c dashboard/mosquitto-dev.conf
   ```
2. In a second terminal, listen to everything: `mosquitto_sub -t "energy/#" -v`
3. In a third, publish a test message:
   ```bash
   mosquitto_pub -t energy/node1/power -m '{"ver":1,"v":5.02,"i":0.41,"p":2.06,"ts":1764340000,"seq":1}'
   ```
   Expected: the message appears in the second terminal.
4. Import [dashboard/flow.json](../../dashboard/flow.json) into Node-RED, deploy, and open the dashboard. Publish more messages and watch the charts.
5. Run the detectors on the synthetic data:
   ```bash
   cd models
   python -m venv .venv && source .venv/bin/activate
   pip install -r requirements.txt
   python generate_synthetic_data.py
   python evaluate.py
   ```
   Expected: a table with recall, precision, false alarms per hour and delay for both detectors.
6. Change the z-score threshold in [zscore.py](../../models/zscore.py) from 3 to 4 and run again. Write down what happens to recall and to false alarms.

Steps 1 to 4 have not been run end to end yet. The files are written from the slides and the flow is valid JSON. Step 5 runs.

## Exercises

Easy:

1. A reading is 5.2 when the recent mean is 5.0 and the spread is 0.1. What is the z-score? (2.)
2. Write the topic for the power reading of a second node. (`energy/node2/power`.)

Medium:

3. For bell-curve noise, 0.27 % of normal readings fall beyond 3 standard deviations. How many false alarms per hour at one reading per second? At one every 10 seconds? (About 9.7 per hour, about 0.97 per hour.)
4. A test has 20 faults, 17 caught, and 5 false alarms in 10 hours. Compute recall, precision and false alarms per hour. (85 %, 17 / 22 which is about 77 %, 0.5 per hour.)
5. Why is the model fitted on normal data only, and why is it tested on runs it did not see?

Hard:

6. Raise the z-score threshold from 3 to 4. Predict, then check with the code, what happens to missed faults and false alarms.
7. Write a Python script that subscribes to `energy/node1/power` with `paho-mqtt` and runs the z-score on live readings.

Checkpoint questions:

- Why does the protective cut run on the board and not in the model?
- What does a retained message do, and what does last will do?
- Why do you store the timestamp and the sequence number?

## Common pitfalls

- Testing the model on the data used to train it.
- An alert that fires all the time, so people ignore it.
- A broker with anonymous access on a shared network.
- Passwords, certificates or real addresses in committed files or screenshots.
- Reporting results from synthetic data as if they were measurements.

## Further reading

- [MQTT getting started](https://mqtt.org/getting-started/)
- [Mosquitto configuration reference](https://mosquitto.org/man/mosquitto-conf-5.html)
- [Node-RED getting started](https://nodered.org/docs/getting-started/)
- [node-red-dashboard](https://flows.nodered.org/node/node-red-dashboard)
- [scikit-learn: novelty and outlier detection](https://scikit-learn.org/stable/modules/outlier_detection.html)
- [Introduction of MQTT](https://www.geeksforgeeks.org/computer-networks/introduction-of-message-queue-telemetry-transport-protocol-mqtt/) (GeeksforGeeks)
- [What is Isolation Forest](https://www.geeksforgeeks.org/machine-learning/what-is-isolation-forest/) (GeeksforGeeks)
- [Introduction to anomaly detection with Python](https://www.geeksforgeeks.org/machine-learning/introduction-to-anomaly-detection-with-python/) (GeeksforGeeks)

## Used in

COM469 IoT Principles and COM473 IoT & Industry 4.0.
