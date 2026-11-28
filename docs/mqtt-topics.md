# MQTT topics

Topic names are our own naming for this project, not a standard. The firmware uses these names in [firmware/include/config.h](../firmware/include/config.h).

| Topic | Direction | Content | Retained | QoS |
| ----- | --------- | ------- | -------- | --- |
| energy/node1/power | board to broker | Measurement, JSON | no | 0 |
| energy/node1/status | board to broker | `online` or `offline` (last will) | yes | 1 |
| energy/node1/alert | board to broker | Alert text | no | 0 |
| energy/node1/cmd/load | dashboard to board | `on` or `off` request | no | 1 |

## Measurement message

```json
{ "ver": 1, "v": 5.02, "i": 0.41, "p": 2.06, "ts": 1764340000, "seq": 1042 }
```

| Field | Unit | Meaning |
| ----- | ---- | ------- |
| ver | - | Format version, so the format can change without breaking old receivers |
| v | V | Voltage |
| i | A | Current |
| p | W | Power |
| ts | s | Unix time, from NTP |
| seq | - | Counter, so a receiver can spot missing messages and put them in order |

## Settings

- QoS: readings 0 or 1, commands 1.
- Retained: the status topic only, so a new dashboard shows the state at once.
- Last will: set on connect. The broker publishes `offline` if the board vanishes.
- Authentication and TLS: the secure setup is in [dashboard/mosquitto.conf](../dashboard/mosquitto.conf) and [dashboard/acl](../dashboard/acl). The firmware connects without TLS for now (port 1883), which is fine on a local lab network and not for anything else.

## Many nodes

Topic names include the site and the node: `energy/<site>/<node>/...`. Each device gets its own login, and the retained status shows who is online.
