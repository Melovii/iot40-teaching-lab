// Tinkercad version of the energy monitor (Arduino Uno stand-in for the ESP32-S3).
// Pins are this example's choice. Match them to your own build.
//   A0: output of the voltage divider   (R1 = 27 kohm, R2 = 10 kohm)
//   A1: output of the shunt amplifier   (shunt 0.1 ohm, op-amp gain 11)
//   D7: MOSFET gate (logic-level N-channel, low-side switch)
#include <Arduino.h>

const int PIN_V = A0;
const int PIN_I = A1;
const int PIN_GATE = 7;

const float VREF = 5.0;            // Arduino reference, ADC is 10 bit
const float DIVIDER = (27.0 + 10.0) / 10.0;  // Vout = Vin * R2 / (R1 + R2)
const float R_SHUNT = 0.1;         // ohm
const float AMP_GAIN = 11.0;       // 1 + Rf / Rg = 1 + 10 k / 1 k

const float LIMIT_HIGH_W = 8.0;    // cut the load at or above this
const float LIMIT_LOW_W = 6.0;     // switch it back on at or below this

bool loadOn = true;

float readVolts() { return analogRead(PIN_V) * VREF / 1023.0 * DIVIDER; }
float readAmps() { return analogRead(PIN_I) * VREF / 1023.0 / AMP_GAIN / R_SHUNT; }

void setup() {
  Serial.begin(9600);
  pinMode(PIN_GATE, OUTPUT);
  digitalWrite(PIN_GATE, HIGH);
}

void loop() {
  float volts = readVolts();
  float amps = readAmps();
  float watts = volts * amps;  // P = V x I, computed in code

  if (loadOn && watts >= LIMIT_HIGH_W) loadOn = false;
  else if (!loadOn && watts <= LIMIT_LOW_W) loadOn = true;
  digitalWrite(PIN_GATE, loadOn ? HIGH : LOW);

  Serial.print(volts, 2); Serial.print(" V  ");
  Serial.print(amps, 3);  Serial.print(" A  ");
  Serial.print(watts, 2); Serial.print(" W  load ");
  Serial.println(loadOn ? "on" : "off");
  delay(200);
}
