#pragma once

#include <Arduino.h>

struct LineReading {
  uint8_t mask;        // bit0 = left outer, bit3 = right outer
  uint8_t activeCount; // 0..4
  bool allBlack;       // all four sensors on the tape
  bool lost;           // no sensor on the tape
  float error;         // negative = line is left, positive = line is right
};

void line_sensor_begin();
LineReading line_sensor_read();
