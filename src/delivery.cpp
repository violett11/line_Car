#include "delivery.h"

#include <Servo.h>

#include "config.h"
#include "pins.h"

// ===========================================================================
// 投放舵机：信号线 D13。
// 上电回 SERVO_HOME_ANGLE，返程第 1/2/3 个投放点分别转到 15/30/45 度。
// ===========================================================================
namespace {
Servo deliveryServo;
}

void delivery_begin() {
  deliveryServo.attach(PIN_DELIVERY_SERVO);
  deliveryServo.write(SERVO_HOME_ANGLE);
}

void delivery_drop(uint8_t point) {
  int angle = SERVO_HOME_ANGLE;
  if (point == 1) {
    angle = SERVO_ANGLE_1;
  } else if (point == 2) {
    angle = SERVO_ANGLE_2;
  } else if (point == 3) {
    angle = SERVO_ANGLE_3;
  }
  deliveryServo.write(angle);
  Serial.print("SERVO POINT=");
  Serial.print(point);
  Serial.print(" ANGLE=");
  Serial.println(angle);
}
