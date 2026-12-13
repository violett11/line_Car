#include <Arduino.h>

#include "config.h"
#include "delivery.h"
#include "line_sensor.h"
#include "motor.h"
#include "pins.h"

enum State {
  STATE_STARTUP,
  TRACK_FORWARD,
  DOING_TURN,
  TRACK_RETURN,
  FINISHED,
};

State currentState = STATE_STARTUP;

int currentBaseSpeed = 0;
unsigned long lastAccelTime = 0;

bool hasCounted = false;
int forwardCrossCount = 0;
int returnCrossCount = 0;

const char* stateName() {
  switch (currentState) {
    case STATE_STARTUP:
      return "STARTUP";
    case TRACK_FORWARD:
      return "FORWARD";
    case DOING_TURN:
      return "TURN";
    case TRACK_RETURN:
      return "RETURN";
    case FINISHED:
      return "FINISHED";
  }
  return "?";
}

void debugPrint(const LineReading& reading) {
  if (!ENABLE_SERIAL_DEBUG) {
    return;
  }

  static unsigned long lastPrintTime = 0;
  const unsigned long now = millis();
  if (now - lastPrintTime < DEBUG_PERIOD_MS) {
    return;
  }
  lastPrintTime = now;

  Serial.print(reading.raw[0]);
  Serial.print('\t');
  Serial.print(reading.raw[1]);
  Serial.print('\t');
  Serial.print(reading.raw[2]);
  Serial.print('\t');
  Serial.print(reading.raw[3]);
  Serial.print("\terr=");
  Serial.print(reading.error, 2);
  Serial.print("\tstate=");
  Serial.println(stateName());
}

void trackLine(const LineReading& reading, int baseSpeed) {
  const int adjust = static_cast<int>(KP * reading.error);

  int leftSpeed = baseSpeed - adjust;
  int rightSpeed = baseSpeed + adjust;

  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  motor_set_pwm(leftSpeed, rightSpeed);
}

void doingTurn() {
  motor_set_pwm(-SPIN_SPEED, -SPIN_SPEED);
  delay(TURN_BACK_MS);

  motor_set_pwm(-SPIN_SPEED + 50, SPIN_SPEED);
  delay(TURN_SPIN_MS);

  motor_set_pwm(SPIN_SPEED - 50, SPIN_SPEED);
  delay(TURN_SETTLE_MS);
}

// void dropPackage1() {
//   Serial.println("Reached Drop Point 1! Dropping...");
//   delivery_pulse(DROP1_MS);
// }

// void dropPackage2() {
//   Serial.println("Reached Drop Point 2! Dropping...");
//   delivery_pulse(DROP2_MS);
// }

// void dropPackage3() {
//   Serial.println("Reached Drop Point 3! Dropping...");
//   delivery_pulse(DROP3_MS);
// } 

void setup() {
  Serial.begin(SERIAL_BAUD);

  motor_begin();
  line_sensor_begin();
  delivery_begin();

  delay(START_DELAY_MS);
}

void loop() {
  const LineReading reading = line_sensor_read();

  switch (currentState) {
    case STATE_STARTUP:
      if (millis() - lastAccelTime >= ACCEL_INTERVAL_MS) {
        lastAccelTime = millis();
        currentBaseSpeed += ACCEL_STEP;

        if (currentBaseSpeed >= BASE_SPEED) {
          currentBaseSpeed = BASE_SPEED;
          motor_set_pwm(BASE_SPEED, BASE_SPEED);
          delay(600);
          currentState = TRACK_FORWARD;
        }
      }

      trackLine(reading, currentBaseSpeed);
      break;

    case TRACK_FORWARD:
      if (reading.allBlack) {
        if (!hasCounted) {
          forwardCrossCount++;
          hasCounted = true;
          Serial.print("CROSS F=");
          Serial.println(forwardCrossCount); 

          if (forwardCrossCount >= FORWARD_CROSS_TARGET) {
            currentState = DOING_TURN;
          } else {
            trackLine(reading, BASE_SPEED);
          }
        }
      } else {
        hasCounted = false;
        trackLine(reading, BASE_SPEED);
      }
      break;

    case DOING_TURN:
      doingTurn();
      currentState = TRACK_RETURN;
      break;

    case TRACK_RETURN:
      if (reading.allBlack) {
        if (!hasCounted) {
          returnCrossCount++;
          hasCounted = true;
          Serial.print("CROSS R=");
          Serial.println(returnCrossCount);

          // if (returnCrossCount == 1) {
          //   //dropPackage1();
          // } else if (returnCrossCount == 2) {
          //   //dropPackage2();
          // } else if (returnCrossCount == 3) {
          //   //dropPackage3();
          // } else 
          if (returnCrossCount >= RETURN_CROSS_FINISH) {
            motor_set_pwm(SPIN_SPEED, SPIN_SPEED);
            delay(250);
            currentState = FINISHED;
          } else {
            trackLine(reading, BASE_SPEED);
          }
        }
      } else {
        hasCounted = false;
        trackLine(reading, BASE_SPEED);
      }
      break;

    case FINISHED:
      motor_stop();
      break;
  }
}
