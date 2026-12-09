#pragma once

#include <Arduino.h>

// 投放机构：L298N #2 A 通道，ENA 接 5V 帽，IN1=A0，IN2=D12。
void delivery_begin();
void delivery_stop();
// 投放电机全速正转 ms 毫秒后停止（阻塞式短脉冲）。
void delivery_pulse(uint16_t ms);
