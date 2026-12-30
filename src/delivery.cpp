#include "delivery.h"

#include <Servo.h>

#include "config.h"
#include "pins.h"

// ===========================================================================
// 投放舵机：信号线 D13。
// 上电时直接回到 SERVO_HOME_ANGLE（默认 0 度），不再执行任何投放动作。
// ===========================================================================
namespace {
Servo deliveryServo;
}

void delivery_begin() {
  deliveryServo.attach(PIN_DELIVERY_SERVO);
  deliveryServo.write(SERVO_HOME_ANGLE);
}
