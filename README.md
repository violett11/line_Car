# line_car_smooth

本工程按最新提供的模拟量四路循迹代码重写，沿用当前小车的实际接线。

## 控制方式

```text
四路 analogRead()
  ↓
权重 {-40, -29, 29, 40} 加权平均
  ↓
error = weightedSum / totalValue
  ↓
adjust = KP * error
  ↓
left  = base + adjust
right = base - adjust
```

当前参数：

```cpp
BASE_SPEED = 100
KP = 40
BLACK_THRESHOLD = 250
WHITE_THRESHOLD = 500
```

本版不使用低通滤波、弯道提前减速或丢线宽限，控制流程与最新提供的代码一致。

## 任务流程

```text
起步加速
  ↓
去程循迹，数到第 4 条全黑横线
  ↓
固定动作掉头
  ↓
返程第 1、2、3 条横线分别投放
  ↓
第 4 条横线短距离前进后停车
```

## 接线

```text
四路红外：
左外 X4 -> A4
左内 X3 -> A3
右内 X2 -> A2
右外 X1 -> A1

前轮 L298N #1：
ENA -> D3，IN1 -> D5，IN2 -> D6
ENB -> D11，IN3 -> D9，IN4 -> D10

投放舵机：
信号线 -> D13
电源正极 -> 5V（建议独立 5V/BEC）
电源负极 -> GND，并与 Arduino GND 共地

原投放 L298N #2 不再使用，A0、D12 空闲。
```

## 现场校准

1. 架空小车，打开 9600 波特率串口；
2. 分别把传感器放在白底和黑线上，记录四个模拟值；
3. 根据实测值修改 `BLACK_THRESHOLD`；
4. 如果修正方向相反，检查传感器左右顺序和电机方向；
5. 测试四路全黑横线能否被识别；
6. 最后测试第 4 条横线后的掉头时间。
