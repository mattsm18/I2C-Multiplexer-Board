#include <Arduino.h>
#include "TCA9548A.h"
#include "AS5600.h"

// OBJECT INSTANTIATION
TCA9548A multiplexer(0x70);
AS5600 encoder0(0x36, Wire, &multiplexer, 0);
AS5600 encoder1(0x36, Wire, &multiplexer, 1);

void setup() {
  Serial.begin(115200);
}

void loop() {
  Serial.print(encoder0.getAngleDegrees());
  Serial.print(",");
  Serial.println(encoder1.getAngleDegrees());
}
