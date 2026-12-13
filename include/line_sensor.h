#pragma once

#include <Arduino.h>

struct LineReading {
  int raw[4] = {0, 0, 0, 0};
  float error = 0.0f;
  bool allBlack = false;
  bool allWhite = false;
};

void line_sensor_begin();
LineReading line_sensor_read();
