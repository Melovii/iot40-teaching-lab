// Project settings. Change values here, not in the code.
// Example values are marked "example". Set your own for your load.
#pragma once

#include <stdint.h>

// Pins (ESP32-S3-DevKitC-1). Avoid strapping pins GPIO0, GPIO3, GPIO45, GPIO46.
constexpr int PIN_I2C_SDA = 8;
constexpr int PIN_I2C_SCL = 9;
constexpr int PIN_LOAD_GATE = 4;  // MOSFET gate, 10 kohm pull-down on the board

// INA219 current monitor (see module 03)
constexpr uint8_t INA219_ADDR = 0x40;
constexpr float R_SHUNT_OHMS = 0.1f;
constexpr float CURRENT_LSB_A = 0.0001f;  // 100 uA per bit

// Timing (see module 03: sample fast, publish slow)
constexpr uint32_t SAMPLE_PERIOD_MS = 10;    // 100 Hz
constexpr uint32_t DECIDE_PERIOD_MS = 100;   // limits applied
constexpr uint32_t PUBLISH_PERIOD_MS = 1000; // 1 Hz
constexpr int FILTER_WINDOW = 16;            // moving average length
constexpr uint32_t WATCHDOG_TIMEOUT_S = 5;

// Power limits with hysteresis (example values for a 12 V, 1 A bench load)
constexpr float POWER_LIMIT_HIGH_W = 8.0f;  // cut the load at or above this
constexpr float POWER_LIMIT_LOW_W = 6.0f;   // overload alert clears at or below this
constexpr uint32_t MIN_OFF_MS = 2000;       // minimum time off before a switch-on command is accepted

// Sanity bounds: a reading outside these is treated as a sensor fault
constexpr float MAX_VALID_VOLTS = 26.0f;
constexpr float MAX_VALID_AMPS = 3.2f;

// MQTT (see docs/mqtt-topics.md)
#define NODE_ID "node1"
#define TOPIC_BASE "energy/" NODE_ID
#define TOPIC_POWER TOPIC_BASE "/power"
#define TOPIC_STATUS TOPIC_BASE "/status"
#define TOPIC_ALERT TOPIC_BASE "/alert"
#define TOPIC_CMD_LOAD TOPIC_BASE "/cmd/load"
constexpr int MQTT_PAYLOAD_VER = 1;
