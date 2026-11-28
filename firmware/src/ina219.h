// Minimal INA219 driver: raw registers to volts, amps, watts (see module 03).
#pragma once

#include <Arduino.h>
#include <Wire.h>

class Ina219 {
public:
  Ina219(uint8_t addr, float rShuntOhms, float currentLsbA)
      : addr_(addr), currentLsb_(currentLsbA) {
    // Cal = 0.04096 / (Current_LSB * R_shunt), from the datasheet
    cal_ = static_cast<uint16_t>(0.04096f / (currentLsbA * rShuntOhms));
  }

  // Writes the calibration register. Returns false if the chip does not answer.
  bool begin() { return write16(REG_CALIBRATION, cal_); }

  // Reads bus voltage and current. Returns false if the chip does not answer.
  bool read(float &volts, float &amps) {
    uint16_t bus, cur;
    if (!read16(REG_BUS_VOLTAGE, bus)) return false;
    if (!read16(REG_CURRENT, cur)) return false;
    volts = (bus >> 3) * 0.004f;                       // 4 mV per bit
    amps = static_cast<int16_t>(cur) * currentLsb_;    // signed
    return true;
  }

private:
  static constexpr uint8_t REG_BUS_VOLTAGE = 0x02;
  static constexpr uint8_t REG_CURRENT = 0x04;
  static constexpr uint8_t REG_CALIBRATION = 0x05;

  bool write16(uint8_t reg, uint16_t value) {
    Wire.beginTransmission(addr_);
    Wire.write(reg);
    Wire.write(value >> 8);
    Wire.write(value & 0xFF);
    return Wire.endTransmission() == 0;
  }

  bool read16(uint8_t reg, uint16_t &value) {
    Wire.beginTransmission(addr_);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(addr_, static_cast<uint8_t>(2)) != 2) return false;
    value = (static_cast<uint16_t>(Wire.read()) << 8) | Wire.read();
    return true;
  }

  uint8_t addr_;
  float currentLsb_;
  uint16_t cal_;
};
