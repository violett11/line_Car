#pragma once

#include <Arduino.h>

// ===========================================================================
// 本工程按照最新提供的模拟量四路循迹实现重写。
// 接线继续使用当前小车的实际引脚，循迹和投放模块不需要改线。
// ===========================================================================

constexpr long     SERIAL_BAUD       = 9600;
constexpr uint16_t START_DELAY_MS    = 1000;
constexpr uint16_t DEBUG_PERIOD_MS   = 100;
constexpr bool     ENABLE_SERIAL_DEBUG = true;

// ---------------------------- 循迹参数 -------------------------------------
// [可调] 基础速度和比例系数，按你提供的实现设置。
constexpr int BASE_SPEED = 90;
constexpr float KP = 40;

// [可调] 模拟量阈值。必须用当前传感器实测黑白值校准。
constexpr int BLACK_THRESHOLD = 300;
constexpr int WHITE_THRESHOLD = 500;

// ---------------------------- 起步加速 -------------------------------------
constexpr int      ACCEL_STEP        = 8;
constexpr uint16_t ACCEL_INTERVAL_MS = 20;

// ---------------------------- 掉头动作 -------------------------------------
constexpr int SPIN_SPEED = 255;
constexpr uint16_t TURN_BACK_MS = 200;
constexpr uint16_t TURN_SPIN_MS = 1000;
constexpr uint16_t TURN_SETTLE_MS = 300;

// ---------------------------- 横线与投放 -----------------------------------
constexpr int FORWARD_CROSS_TARGET = 4 ;
constexpr int RETURN_CROSS_FINISH = 4;

// 投放舵机：上电回 0 度，返程三个投放点分别转到 15、30、45 度。
constexpr int SERVO_HOME_ANGLE = 0;
constexpr int SERVO_ANGLE_1 = 15;
constexpr int SERVO_ANGLE_2 = 30;
constexpr int SERVO_ANGLE_3 = 45;

// ---------------------------- 方向 -----------------------------------------
// [可调] 某个轮子方向反了就改对应值。
constexpr bool LEFT_MOTOR_INVERT = true;
constexpr bool RIGHT_MOTOR_INVERT = false;
