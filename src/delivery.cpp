#include "delivery.h"

#include "config.h"
#include "pins.h"

// ===========================================================================
// 投放机构：L298N #2 的 A 通道，全速短脉冲投放
// ---------------------------------------------------------------------------
// 接线保持不变：
//   ENA -> 5V 跳线帽（常使能）
//   IN1 -> A0
//   IN2 -> D12
// ===========================================================================

void delivery_begin() {
  pinMode(PIN_DELIVERY_IN1, OUTPUT);
  pinMode(PIN_DELIVERY_IN2, OUTPUT);
  delivery_stop();
}

void delivery_stop() {
  digitalWrite(PIN_DELIVERY_IN1, LOW);
  digitalWrite(PIN_DELIVERY_IN2, LOW);
}

void delivery_pulse(uint16_t ms) {
  if (DELIVERY_MOTOR_INVERT) {
    digitalWrite(PIN_DELIVERY_IN1, LOW);
    digitalWrite(PIN_DELIVERY_IN2, HIGH);
  } else {
    digitalWrite(PIN_DELIVERY_IN1, HIGH);
    digitalWrite(PIN_DELIVERY_IN2, LOW);
  }
  delay(ms);
  delivery_stop();
}
