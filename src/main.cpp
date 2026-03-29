#include <Arduino.h>
#include "shoulder_droid.h"

ShoulderDroid droid;

void setup() {
  //Serial.begin(9600);
  //Serial.println("Starting Droid");
  droid.setup();
}

void loop() {
  droid.process();
}