// ESP32-S3 energy monitor: sample -> filter -> decide -> publish -> obey commands.
// Safe by default: the load is off at boot and the protective cut runs locally,
// without Wi-Fi or the broker. See firmware/README.md.

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include <time.h>

#include "config.h"
#include "control.h"
#include "ina219.h"
#include "moving_average.h"
#include "secrets.h"  // copy include/secrets.example.h to include/secrets.h

static WiFiClient wifi;
static PubSubClient mqtt(wifi);
static Ina219 ina(INA219_ADDR, R_SHUNT_OHMS, CURRENT_LSB_A);
static LoadController load(POWER_LIMIT_HIGH_W, POWER_LIMIT_LOW_W, MIN_OFF_MS);

static MovingAverage<FILTER_WINDOW> avgVolts, avgAmps;
static bool sensorOk = false;
static uint32_t seq = 0;
static uint32_t lastSample, lastDecide, lastPublish, lastNetTry;
static bool lastOverload = false;

static void setLoad(bool on) { digitalWrite(PIN_LOAD_GATE, on ? HIGH : LOW); }

static void publishStatus(const char *text) {
  if (mqtt.connected()) mqtt.publish(TOPIC_STATUS, text, true);
}

static void publishAlert(const char *text) {
  if (mqtt.connected()) mqtt.publish(TOPIC_ALERT, text, false);
}

// Commands are requests. The board checks them against its own limits.
static void onMessage(char *topic, byte *payload, unsigned int len) {
  if (strcmp(topic, TOPIC_CMD_LOAD) != 0) return;
  uint32_t now = millis();
  if (len == 2 && memcmp(payload, "on", 2) == 0) {
    if (!load.requestOn(sensorOk, now)) publishAlert("on request refused");
  } else if (len == 3 && memcmp(payload, "off", 3) == 0) {
    load.requestOff(now);
  }
  setLoad(load.isOn());
}

// Never blocks: sampling and the local cut must keep running with the network down.
static void keepNetworkAlive(uint32_t now) {
  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastNetTry > 5000) {
      lastNetTry = now;
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    return;
  }
  if (!mqtt.connected()) {
    if (now - lastNetTry < 5000) return;
    lastNetTry = now;
    const char *user = MQTT_USER[0] ? MQTT_USER : nullptr;
    const char *pass = MQTT_USER[0] ? MQTT_PASSWORD : nullptr;
    // Last will: the broker publishes "offline" (retained) if we vanish.
    if (mqtt.connect(NODE_ID, user, pass, TOPIC_STATUS, 1, true, "offline")) {
      mqtt.subscribe(TOPIC_CMD_LOAD, 1);
      publishStatus("online");
    }
  }
}

static void publishReading(float v, float i, float p) {
  char msg[128];
  snprintf(msg, sizeof(msg),
           "{\"ver\":%d,\"v\":%.2f,\"i\":%.3f,\"p\":%.2f,\"ts\":%lu,\"seq\":%lu}",
           MQTT_PAYLOAD_VER, v, i, p, static_cast<unsigned long>(time(nullptr)),
           static_cast<unsigned long>(seq++));
  mqtt.publish(TOPIC_POWER, msg, false);
}

void setup() {
  pinMode(PIN_LOAD_GATE, OUTPUT);
  setLoad(false);  // safe state first, before anything can fail

  Serial.begin(115200);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Wire.setTimeOut(50);  // a stuck bus must not hang the loop
  sensorOk = ina.begin();

  esp_task_wdt_init(WATCHDOG_TIMEOUT_S, true);  // reset to the safe state if we hang
  esp_task_wdt_add(nullptr);

  WiFi.mode(WIFI_STA);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
  configTime(0, 0, "pool.ntp.org");
}

void loop() {
  esp_task_wdt_reset();
  uint32_t now = millis();

  if (now - lastSample >= SAMPLE_PERIOD_MS) {
    lastSample = now;
    float v, i;
    if (ina.read(v, i) && v >= 0 && v <= MAX_VALID_VOLTS && fabsf(i) <= MAX_VALID_AMPS) {
      sensorOk = true;
      avgVolts.add(v);
      avgAmps.add(i);
    } else {
      sensorOk = false;
    }
  }

  if (now - lastDecide >= DECIDE_PERIOD_MS) {
    lastDecide = now;
    float watts = avgVolts.value() * avgAmps.value();
    if (load.update(watts, sensorOk, now)) {
      publishAlert(load.sensorFault() ? "sensor lost, load off" : "power limit, load off");
    }
    setLoad(load.isOn());
    if (load.overload() != lastOverload) {
      lastOverload = load.overload();
      publishAlert(lastOverload ? "overload" : "overload cleared");
    }
  }

  keepNetworkAlive(now);
  mqtt.loop();

  if (now - lastPublish >= PUBLISH_PERIOD_MS) {
    lastPublish = now;
    if (mqtt.connected() && sensorOk) {
      float v = avgVolts.value(), i = avgAmps.value();
      publishReading(v, i, v * i);
    }
  }
}
