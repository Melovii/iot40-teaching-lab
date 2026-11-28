// Protective logic for the load switch. No hardware access, so it can be unit tested.
//
// Rules (see module 03, "Fail-safe firmware"):
//  - the load is off at boot and stays off until a valid "on" command arrives
//  - sensor lost or a reading out of range: load off at once
//  - power at or above the high limit: load off at once (the cut never waits)
//  - the overload alert clears only when power falls to the low limit (hysteresis)
//  - an "on" command is refused while the sensor is bad, while overloaded,
//    or before the minimum off time has passed
#pragma once

#include <stdint.h>

class LoadController {
public:
  LoadController(float highW, float lowW, uint32_t minOffMs)
      : highW_(highW), lowW_(lowW), minOffMs_(minOffMs) {}

  bool isOn() const { return on_; }
  bool overload() const { return overload_; }
  bool sensorFault() const { return sensorFault_; }

  // Call on every decision tick. Returns true if the load state changed.
  bool update(float watts, bool sensorOk, uint32_t nowMs) {
    sensorFault_ = !sensorOk;
    if (!sensorOk) return switchOff(nowMs);
    if (watts >= highW_) {
      overload_ = true;
      return switchOff(nowMs);
    }
    if (watts <= lowW_) overload_ = false;
    return false;
  }

  // "on" command. Returns true if the load is on afterwards.
  bool requestOn(bool sensorOk, uint32_t nowMs) {
    if (on_) return true;
    if (!sensorOk || overload_) return false;
    if (hasOffTime_ && (nowMs - lastOffMs_) < minOffMs_) return false;
    on_ = true;
    return true;
  }

  // "off" command. Always accepted.
  void requestOff(uint32_t nowMs) { switchOff(nowMs); }

private:
  bool switchOff(uint32_t nowMs) {
    if (!on_) return false;
    on_ = false;
    lastOffMs_ = nowMs;
    hasOffTime_ = true;
    return true;
  }

  float highW_;
  float lowW_;
  uint32_t minOffMs_;
  bool on_ = false;
  bool overload_ = false;
  bool sensorFault_ = false;
  bool hasOffTime_ = false;
  uint32_t lastOffMs_ = 0;
};
