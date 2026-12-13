#include "line_sensor.h"

#include "config.h"
#include "pins.h"

namespace {

const uint8_t kSensorPins[4] = {
    PIN_LINE_LEFT_OUTER,
    PIN_LINE_LEFT_INNER,
    PIN_LINE_RIGHT_INNER,
    PIN_LINE_RIGHT_OUTER,
};

// [可调，谨慎] 从左到右的位置权重，必须保持左右对称。
const int kWeights[4] = {-40, -29, 29, 40};

}  // namespace

void line_sensor_begin() {
  for (uint8_t i = 0; i < 4; ++i) {
    pinMode(kSensorPins[i], INPUT);
  }
}

LineReading line_sensor_read() {
  LineReading reading;
  long weightedSum = 0;
  long totalValue = 0;

  for (uint8_t i = 0; i < 4; ++i) {
    reading.raw[i] = analogRead(kSensorPins[i]);
    weightedSum += static_cast<long>(reading.raw[i]) * kWeights[i];
    totalValue += reading.raw[i];
  }

  // 防止全部读数为 0 时发生除零。
  if (totalValue > 0) {
    reading.error =
        static_cast<float>(weightedSum) /
        static_cast<float>(totalValue);
  }

  reading.allBlack =
      reading.raw[0] < BLACK_THRESHOLD &&
      reading.raw[1] < BLACK_THRESHOLD &&
      reading.raw[2] < BLACK_THRESHOLD &&
      reading.raw[3] < BLACK_THRESHOLD;

  reading.allWhite =
      reading.raw[0] > WHITE_THRESHOLD &&
      reading.raw[1] > WHITE_THRESHOLD &&
      reading.raw[2] > WHITE_THRESHOLD &&
      reading.raw[3] > WHITE_THRESHOLD;

  return reading;
}
