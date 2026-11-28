# Dashboard and broker

Mosquitto routes the MQTT messages and a Node-RED dashboard shows them. A dashboard is just another subscriber: the board, the dashboard and the model never talk to each other directly, only through the broker. Used in [module 04](../modules/04-end-to-end-iot/README.md).

## Status

| File | Checked |
| ---- | ------- |
| [flow.json](flow.json) | valid JSON, 18 nodes. Not yet imported into Node-RED |
| [mosquitto-dev.conf](mosquitto-dev.conf) | not yet run |
| [mosquitto.conf](mosquitto.conf) and [acl](acl) | not yet run. Taken from the module 04 slides |

## What the dashboard shows

- Charts of power, current and voltage over time
- A gauge for present power
- An alert pop-up for messages on the alert topic
- Board status (online or offline, from the retained status and last-will messages)
- A load switch that sends an on or off request. The board checks it against its own limits.

## Quick start (first lab, local machine only)

1. Install [Mosquitto](https://mosquitto.org/) and [Node-RED](https://nodered.org/docs/getting-started/).
2. In Node-RED, install the [node-red-dashboard](https://flows.nodered.org/node/node-red-dashboard) nodes (menu, Manage palette).
3. Start the broker: `mosquitto -c dashboard/mosquitto-dev.conf`
4. Check it: `mosquitto_sub -t "energy/#" -v` in one terminal, and in another `mosquitto_pub -t energy/node1/status -m online`
5. Import [flow.json](flow.json) into Node-RED (menu, Import) and deploy. Open `/ui` on the Node-RED address.

The dev config accepts anyone on the local machine, with no encryption. Use it for the first lab only.

## Secure setup

[mosquitto.conf](mosquitto.conf) turns on TLS on port 8883, no anonymous users, one login per device and an access list ([acl](acl)) so the board can only write its own topics and read its own command topic. Create the password file and certificates first, as the comments in the file say. Passwords, certificates and real addresses never go in the repository. They are listed in `.gitignore`.

## Topics

See [../docs/mqtt-topics.md](../docs/mqtt-topics.md).
