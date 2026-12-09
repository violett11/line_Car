#include <Arduino.h>

#include "config.h"
#include "delivery.h"
#include "line_sensor.h"
#include "motor.h"
#include "pins.h"

// ===========================================================================
// PWM 循迹 + 状态机（结合 PWM控制.docx，接线保持原方案）
// ---------------------------------------------------------------------------
// 状态：
//   STARTUP     起步加速到 BASE_SPEED
//   TRACK_FORWARD 循迹前进，数 4 条横线后掉头
//   DOING_TURN  掉头动作
//   TRACK_RETURN 循迹返回，横线 1/2/3 各投放一次，第 4 条停车
//   FINISHED    停车
// ===========================================================================

namespace {

enum class CarState : uint8_t {
  STARTUP,
  TRACK_FORWARD,
  DOING_TURN,
  TRACK_RETURN,
  FINISHED,
};

CarState state = CarState::STARTUP;

int currentBaseSpeed = 0;  // 起步阶段逐渐增加的基础速度
uint32_t lastAccel = 0;
uint32_t lastControl = 0;

bool hasCounted = false;
int forwardCrossCount = 0;
int returnCrossCount = 0;
uint8_t allBlackCount = 0;

void selfTest() {
  pinMode(PIN_STATUS_LED, OUTPUT);
  for (uint8_t i = 0; i < 3; ++i) {
    digitalWrite(PIN_STATUS_LED, HIGH);
    delay(120);
    digitalWrite(PIN_STATUS_LED, LOW);
    delay(120);
  }
}

const char* stateName() {
  switch (state) {
    case CarState::STARTUP:
      return "STARTUP";
    case CarState::TRACK_FORWARD:
      return "FORWARD";
    case CarState::DOING_TURN:
      return "TURN";
    case CarState::TRACK_RETURN:
      return "RETURN";
    case CarState::FINISHED:
      return "FINISH";
  }
  return "?";
}

void debugPrint(const LineReading& reading, int left, int right) {
  static uint32_t lastPrint = 0;
  const uint32_t now = millis();
  if (now - lastPrint < DEBUG_PERIOD_MS) {
    return;
  }
  lastPrint = now;

  Serial.print("mask=");
  Serial.print(reading.mask, BIN);
  Serial.print(" n=");
  Serial.print(reading.activeCount);
  Serial.print(" err=");
  Serial.print(reading.error, 2);
  Serial.print(" L=");
  Serial.print(left);
  Serial.print(" R=");
  Serial.print(right);
  Serial.print(" state=");
  Serial.println(stateName());
}

// 按误差做 PWM 差速：左 = base + Kp*error，右 = base - Kp*error。
void trackLine() {
  const LineReading reading = line_sensor_read();

  if (reading.lost) {
    // 看不到线：停车，等线回来。
    motor_stop();
    debugPrint(reading, 0, 0);
    return;
  }

  const int adjust = (int)(KP * reading.error);
  int left = currentBaseSpeed + adjust;
  int right = currentBaseSpeed - adjust;
  left = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  motor_set_pwm(left, right);
  digitalWrite(PIN_STATUS_LED, LOW);
  debugPrint(reading, left, right);
}

// 掉头：双轮反转 -> 左反转右正转 -> 回正一小段。
void doingTurn() {
  digitalWrite(PIN_STATUS_LED, HIGH);
  motor_set_pwm(-SPIN_SPEED, -SPIN_SPEED);
  delay(TURN_BACK_MS);

  motor_set_pwm(-SPIN_SPEED, SPIN_SPEED);
  delay(TURN_SPIN_MS);

  motor_set_pwm(SPIN_SPEED - 50, SPIN_SPEED);
  delay(TURN_SETTLE_MS);

  motor_stop();
  digitalWrite(PIN_STATUS_LED, LOW);
}

void dropPackage(uint16_t ms) {
  // 投放时底盘不停，车继续压过横线；停下会卡在横线上不再计数。
  delivery_pulse(ms);
}

}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD);
  selfTest();

  line_sensor_begin();
  motor_begin();
  delivery_begin();

  Serial.println();
  Serial.println("line_car ready (PWM state machine)");
  Serial.println("Starting in 2 s...");
  delay(START_DELAY_MS);

  lastControl = millis();
  lastAccel = millis();
}

void loop() {
  const uint32_t now = millis();
  if (now - lastControl < CONTROL_PERIOD_MS) {
    return;
  }
  lastControl = now;

  const LineReading reading = line_sensor_read();

  // 连续多次 1111 才认为是横向黑线，避免光线干扰造成的偶发误判。
  if (reading.allBlack) {
    if (allBlackCount < 255) {
      allBlackCount++;
    }
  } else {
    allBlackCount = 0;
  }
  const bool confirmedAllBlack = (allBlackCount >= ALL_BLACK_CONFIRM_COUNT);

  switch (state) {
    case CarState::STARTUP:
      // 起步阶段逐步加速。
      if (now - lastAccel >= ACCEL_INTERVAL_MS) {
        lastAccel = now;
        currentBaseSpeed += ACCEL_STEP;
        if (currentBaseSpeed >= BASE_SPEED) {
          currentBaseSpeed = BASE_SPEED;
          state = CarState::TRACK_FORWARD;
        }
      }
      trackLine();
      break;

    case CarState::TRACK_FORWARD:
      if (confirmedAllBlack) {
        if (!hasCounted) {
          hasCounted = true;
          forwardCrossCount++;
          Serial.print("CROSS F=");
          Serial.println(forwardCrossCount);
        }
        if (forwardCrossCount >= FORWARD_CROSS_TARGET) {
          state = CarState::DOING_TURN;
        } else {
          trackLine();
        }
      } else {
        hasCounted = false;
        trackLine();
      }
      break;

    case CarState::DOING_TURN:
      doingTurn();
      state = CarState::TRACK_RETURN;
      break;

    case CarState::TRACK_RETURN:
      if (confirmedAllBlack) {
        if (!hasCounted) {
          hasCounted = true;
          returnCrossCount++;
          Serial.print("CROSS R=");
          Serial.println(returnCrossCount);

          if (returnCrossCount == 1) {
            dropPackage(DROP1_MS);
          } else if (returnCrossCount == 2) {
            dropPackage(DROP2_MS);
          } else if (returnCrossCount == 3) {
            dropPackage(DROP3_MS);
          } else if (returnCrossCount >= RETURN_CROSS_FINISH) {
            motor_set_pwm(SPIN_SPEED - 10, SPIN_SPEED);
            delay(TURN_SETTLE_MS);
            motor_stop();
            state = CarState::FINISHED;
          } else {
            trackLine();
          }
        }
      } else {
        hasCounted = false;
        trackLine();
      }
      break;

    case CarState::FINISHED:
      motor_stop();
      debugPrint(reading, 0, 0);
      break;
  }
}
