#pragma once

#include <Arduino.h>

// 前轮 PWM 差速接口：left/right 为带符号 PWM，-255~255。
void motor_begin();
void motor_stop();
void motor_set_pwm(int left_pwm, int right_pwm);
