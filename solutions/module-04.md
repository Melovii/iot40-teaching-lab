# Module 04 solutions

Questions: [exercises/module-04.md](../exercises/module-04.md)

## Easy

1. z = (5.2 - 5.0) / 0.1 = **2**. This is below the usual limit of 3, so no alert.
2. `energy/node2/power`. With several sites the form is `energy/<site>/<node>/power` (see [docs/mqtt-topics.md](../docs/mqtt-topics.md)).

## Medium

3. One reading per second is 3600 readings an hour: 3600 x 0.0027 = **about 9.7 false alarms per hour**. One every 10 seconds is 360 readings: **about 0.97 per hour**. This is why a plain threshold on every sample is too noisy, and why the detector asks for several alerts in a row (persistence).
4. Recall = 17 / 20 = **85 %**. Precision = 17 / (17 + 5) = 17 / 22 = **about 77 %**. False alarms per hour = 5 / 10 = **0.5**.
5. Faults are rare, many different kinds exist and you seldom have labelled examples, but normal data is plentiful. So the model learns what normal looks like and flags what does not fit. It is tested on runs it did not see because a model always scores well on the data it was fitted to. Only unseen runs show how it will behave on new data.
6. Prediction: a higher threshold lowers false alarms and raises missed faults. The check, with `rolling_zscore_alerts` on the synthetic **test** runs (2.5 hours, 12 faults):

   | Persistence | Threshold | Caught | False alarms per hour |
   | ----------- | --------- | ------ | --------------------- |
   | 3 (default) | 2 | 10 / 12 | 0.4 |
   | 3 (default) | 3 | 8 / 12 | 0.0 |
   | 3 (default) | 4 | 8 / 12 | 0.0 |
   | 1 | 3 | 12 / 12 | 10.8 |
   | 1 | 4 | 12 / 12 | 0.0 |

   Between 3 and 4 **nothing changes** with the default settings: 8 of 12 caught and no false alarms both times. Do not stop at the prediction. The 4 missed faults are subtle: their mean power moves by only about 0.1 W, and |z| goes above the limit for at most 2 readings in a row, while the default needs 3 in a row. So the threshold is not what limits them, and with persistence 1 they are caught (12 of 12). There the threshold does what you predicted: 10.8 false alarms per hour at 3, none at 4. The lesson: threshold and persistence trade off together, and these numbers describe a simulation tuned by hand, not real equipment.

7. A reference script. The detector class and message handler were run on made-up readings with the MQTT library stubbed out. The MQTT part needs `paho-mqtt` 2.x and a running broker, and has not been run against one. Set the login in the environment, never in the file.

   ```python
   """Subscribe to energy/node1/power and run a rolling z-score on live readings."""

   import json
   import os
   from collections import deque

   import numpy as np
   import paho.mqtt.client as mqtt

   HOST = os.environ.get("MQTT_HOST", "localhost")
   PORT = int(os.environ.get("MQTT_PORT", "1883"))
   TOPIC = "energy/node1/power"
   WINDOW, THRESHOLD, PERSISTENCE, MIN_STD = 60, 3.0, 3, 1e-3


   class LiveZScore:
       def __init__(self):
           self.recent = deque(maxlen=WINDOW)
           self.streak = 0

       def update(self, x):
           """Return (z, in_alert). No score until the window is full."""
           if len(self.recent) < WINDOW:
               self.recent.append(x)
               return None, False
           arr = np.asarray(self.recent)
           z = (x - arr.mean()) / max(arr.std(), MIN_STD)
           self.recent.append(x)
           self.streak = self.streak + 1 if abs(z) > THRESHOLD else 0
           return z, self.streak >= PERSISTENCE


   detector = LiveZScore()


   def on_connect(client, userdata, flags, reason_code, properties):
       client.subscribe(TOPIC, qos=0)


   def on_message(client, userdata, msg):
       try:
           watts = float(json.loads(msg.payload)["p"])
       except (ValueError, KeyError, TypeError):
           return  # ignore malformed messages
       z, alert = detector.update(watts)
       if z is not None:
           print(f"p={watts:.2f} W  z={z:+.2f}  {'ALERT' if alert else 'ok'}")


   client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
   user = os.environ.get("MQTT_USER")
   if user:
       client.username_pw_set(user, os.environ.get("MQTT_PASSWORD"))
   client.on_connect = on_connect
   client.on_message = on_message
   client.connect(HOST, PORT)
   client.loop_forever()
   ```

   Marking points: it parses the JSON `p` field, keeps a window of recent readings, scores each reading **before** adding it, uses a persistence count, and ignores bad messages. An alert should go to `energy/node1/alert` for extra credit, and the model must not command the load by itself.

## Checkpoint questions

- **Cut on the board:** the board must protect the load when the network, the broker or the laptop is down, or under attack, and a model can be wrong. The model only adds alerts and advice.
- **Retained and last will:** a *retained* message is stored by the broker and given to every new subscriber at once (a new dashboard sees the last status immediately). A *last will* is a message the client registers at connect time and the broker publishes if the client vanishes without disconnecting. Used together on the status topic, the dashboard always shows whether the board is online or offline.
- **Timestamp and sequence number:** the timestamp says when the reading was taken, which you need to line up data and train models. The sequence number lets a receiver spot lost, duplicated or out-of-order messages, and works even when the clock is wrong.
