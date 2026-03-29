#pragma once
#include <Servo.h>
#include <Arduino.h>

class AsyncServo {
  Servo servo;
  int  lastDeg = 90;             // last command we sent
  int  startDeg = 90;
  int  targetDeg = 90;
  unsigned long startMs = 0;
  unsigned long durationMs = 0;
  bool moving = false;

public:

  void attach(int pin) {
    servo.attach(pin);
    startMs = millis();
  }

  void attach(int pin, int startAngle) {
    servo.attach(pin);
    lastDeg = startDeg = targetDeg = constrain(startAngle, 0, 180);
    startMs = millis();
    moveTo(startAngle, 2000);
  }

  // schedule a move to 'deg' that takes 'ms' milliseconds
  void moveTo(int deg, unsigned long ms) {
    deg = constrain(deg, 0, 180);
    if (ms == 0) {               // instant
      targetDeg = startDeg = lastDeg = deg;
      servo.write(lastDeg);
      moving = false;
      return;
    }
    startDeg   = lastDeg;        // begin from current commanded angle
    targetDeg  = deg;
    startMs    = millis();
    durationMs = ms;
    moving     = true;
  }

  // call often (each loop). returns true if currently moving
  bool update() {
    if (!moving) return false;
    unsigned long now = millis();
    unsigned long elapsed = now - startMs;
    if (elapsed >= durationMs) {
      lastDeg = targetDeg;
      servo.write(lastDeg);
      moving = false;
      return false;
    }
    // linear interpolation
    float t = (float)elapsed / (float)durationMs;          // 0..1
    int cmd = (int)(startDeg + (targetDeg - startDeg) * t + 0.5f);
    if (cmd != lastDeg) {
      lastDeg = cmd;
      servo.write(lastDeg);
    }
    return true;
  }
};


