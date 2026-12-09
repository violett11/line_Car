#pragma once

#include <Arduino.h>

// ===========================================================================
// 引脚映射表
// ---------------------------------------------------------------------------
// 说明：
// 1. 四路红外传感器完全按照你发的接线图：X2/X1/X3/X4 -> A2/A1/A3/A4。
// 2. 书上图只画了 Arduino 的 6 个脚（5/6/9/10/11/12），但两块 L298N
//    如果 ENA/ENB 都接 PWM，需要 9 根控制线，数量对不上。图中很可能是
//    用跳线帽把 ENA/ENB 常使能，只控制 IN1~IN4 / IN1~IN2，所以只能
//    全速开关，不能差速调速。
//    本代码改成 ENA/ENB 接 PWM，能独立调速；因此引脚比书上多。
// 3. L298N #2 只使用 A 通道驱动投放电机，B 通道不用。
// ===========================================================================

// ------------------------- 四路红外循迹传感器 ------------------------------
// 实际板子丝印从左到右：X1、X2、X3、X4。
// 按当前车头朝下的安装方向（接头朝车尾）：
//   X4 -> A4  左外
//   X3 -> A3  左内
//   X2 -> A2  右内
//   X1 -> A1  右外
// 黑线为低电平有效，LINE_ACTIVE_LOW = true。
constexpr uint8_t PIN_LINE_LEFT_OUTER  = A4;  // 左外 -> X4
constexpr uint8_t PIN_LINE_LEFT_INNER  = A3;  // 左内 -> X3
constexpr uint8_t PIN_LINE_RIGHT_INNER = A2;  // 右内 -> X2
constexpr uint8_t PIN_LINE_RIGHT_OUTER = A1;  // 右外 -> X1
constexpr uint8_t LINE_ACTIVE_LEVEL    = HIGH;

// ---------------------- L298N #1：前轮 PWM 差速驱动 ------------------------
// 接线保持不变：ENA=D3，ENB=D11，IN1~IN4=D5/D6/D9/D10。
// ENA/ENB 用 PWM 调速；若帽子插着，PWM 无效（需拔帽）。
constexpr uint8_t PIN_DRIVE_LEFT_EN   = 3;   // ENA，PWM
constexpr uint8_t PIN_DRIVE_LEFT_IN1  = 5;   // 左电机方向 1
constexpr uint8_t PIN_DRIVE_LEFT_IN2  = 6;   // 左电机方向 2

constexpr uint8_t PIN_DRIVE_RIGHT_EN  = 11;  // ENB，PWM
constexpr uint8_t PIN_DRIVE_RIGHT_IN3 = 9;   // 右电机方向 1
constexpr uint8_t PIN_DRIVE_RIGHT_IN4 = 10;  // 右电机方向 2

// ---------------------- L298N #2：投放机构电机 -----------------------------
// 投放机构使用“全速开关”接法：
//   ENA 用跳线帽接 5V（常使能，不接 Arduino）
//   IN1 -> A0（从 D11 移过来，把 D11 让给 ENB）
//   IN2 -> D12（保持原图）
// 代码只控制 IN1/IN2 的方向，不输出 PWM；
// 电机速度就是 12V 电源下的全速。
// B 通道不用：ENB、IN3、IN4 接地，避免电机乱转。
constexpr uint8_t PIN_DELIVERY_IN1 = A0;  // 投放电机方向 1
constexpr uint8_t PIN_DELIVERY_IN2 = 12;  // 投放电机方向 2

// 板载 LED，用于自检和丢线闪烁提示。
constexpr uint8_t PIN_STATUS_LED = LED_BUILTIN;  // D13
