#pragma once

// ===========================================================================
// PWM 循迹 + 状态机参数（结合 PWM控制.docx，接线保持原方案）
// ---------------------------------------------------------------------------
// 前轮：ENA=D3，ENB=D11，IN1~IN4=D5/D6/D9/D10
// 投放：L298N #2 A 通道，ENA=5V 帽，IN1=A0，IN2=D12
// 红外：左外 X4->A4，左内 X3->A3，右内 X2->A2，右外 X1->A1
// ===========================================================================

constexpr long     SERIAL_BAUD       = 115200;
constexpr uint16_t CONTROL_PERIOD_MS = 2;      // 主循环周期 2 ms
constexpr uint16_t START_DELAY_MS    = 2000;   // 上电等待 2 秒
constexpr uint16_t DEBUG_PERIOD_MS   = 200;    // 串口打印间隔

// ---------------------------- 循迹速度 -------------------------------------
constexpr uint8_t BASE_SPEED = 70;  // 文件中的 baseSpeed
constexpr uint8_t MAX_SPEED  = 200;  // 文件中的 maxSpeed（保留，实际按 ±255 限幅）
constexpr float   KP         = 50.0f; 

// ---------------------------- 起步加速 -------------------------------------
constexpr uint8_t  ACCEL_STEP     = 8;   // 每次加速步长
constexpr uint16_t ACCEL_INTERVAL_MS = 20; // 加速间隔

// ---------------------------- 掉头动作 -------------------------------------
constexpr uint8_t  SPIN_SPEED     = 255;  // 文件中的 spinSpeed
constexpr uint16_t TURN_BACK_MS   = 300;  // 双轮反转
constexpr uint16_t TURN_SPIN_MS   = 740;  // 左反转右正转
constexpr uint16_t TURN_SETTLE_MS = 250;  // 回正一段

// ---------------------------- 投放脉冲 -------------------------------------
constexpr uint16_t DROP1_MS = 11;
constexpr uint16_t DROP2_MS = 14;
constexpr uint16_t DROP3_MS = 40;

// ---------------------------- 状态机 ---------------------------------------
constexpr uint8_t ALL_BLACK_CONFIRM_COUNT = 3;  // 连续 3 次 1111 才算横线（5ms 采样）
constexpr uint8_t FORWARD_CROSS_TARGET = 4;  // 去程数到 4 条横线后掉头
constexpr uint8_t RETURN_CROSS_FINISH  = 4;  // 返程第 4 条横线后停车

// ---------------------------- 方向 / 电平 -----------------------------------
constexpr bool LEFT_MOTOR_INVERT  = true;   // 左前轮两根线已对调
constexpr bool RIGHT_MOTOR_INVERT = false;
constexpr bool DELIVERY_MOTOR_INVERT = false;
constexpr bool LINE_ACTIVE_LOW    = true;   // 黑线低电平有效
