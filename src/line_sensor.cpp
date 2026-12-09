#include "line_sensor.h"

#include "config.h"
#include "pins.h"

// ===========================================================================
// 四路红外循迹
// ---------------------------------------------------------------------------
// 传感器板丝印从左到右：X1、X2、X3、X4
// 按当前车头朝下的安装方向：
//   X4 -> A4 左外，X3 -> A3 左内，X2 -> A2 右内，X1 -> A1 右外
//
// 给每个传感器一个“位置权重”：
//   左外 -1.5，左内 -0.5，右内 +0.5，右外 +1.5
//
// 例如只有左内 X3 看到黑线：
//   error = (-0.5) / 1 = -0.5  -> 线在左边，车应该左转
// 例如只有右外 X1 看到黑线：
//   error = (+1.5) / 1 = +1.5  -> 线在右边，车应该右转
// 四个都看到：
//   error = 0，视为横向黑线/路口标记
// 四个都看不到：
//   lost = true，进入丢线保护
// ===========================================================================
namespace {

constexpr uint8_t kSensorCount = 4;

const uint8_t kSensorPins[kSensorCount] = {
    PIN_LINE_LEFT_OUTER,   // A4, X4
    PIN_LINE_LEFT_INNER,   // A3, X3
    PIN_LINE_RIGHT_INNER,  // A2, X2
    PIN_LINE_RIGHT_OUTER,  // A1, X1
};

const float kWeights[kSensorCount] = {-1.5f, -0.5f, 0.5f, 1.5f};

}  // namespace

void line_sensor_begin() {
  // 四路信号都当数字输入用：黑线为 HIGH，白底为 LOW。
  for (uint8_t i = 0; i < kSensorCount; ++i) {
    // 低电平有效时启用内部上拉：传感器没接/悬空时读到 HIGH，不会误判成全黑。
    pinMode(kSensorPins[i], LINE_ACTIVE_LOW ? INPUT_PULLUP : INPUT);
  }
}

LineReading line_sensor_read() {
  LineReading reading{};
  reading.mask = 0;
  reading.activeCount = 0;
  reading.allBlack = false;
  reading.lost = false;
  reading.error = 0.0f;

  float sum = 0.0f;

  for (uint8_t i = 0; i < kSensorCount; ++i) {
    const int value = digitalRead(kSensorPins[i]);

    // 默认黑线为 HIGH；如果实际模块相反，把 LINE_ACTIVE_LOW 设为 true。
    const bool active = LINE_ACTIVE_LOW ? (value == LOW)
                                        : (value == LINE_ACTIVE_LEVEL);
    if (!active) {
      continue;
    }

    // bit0=左外 X4，bit1=左内 X3，bit2=右内 X2，bit3=右外 X1。
    reading.mask |= (uint8_t)(1u << i);
    reading.activeCount++;
    sum += kWeights[i];
  }

  reading.allBlack = (reading.activeCount == kSensorCount);
  reading.lost = (reading.activeCount == 0);

  // 只有看到线的传感器才参与平均，避免“没看到”的传感器把误差拉偏。
  if (!reading.lost) {
    reading.error = sum / (float)reading.activeCount;
  }

  return reading;
}
