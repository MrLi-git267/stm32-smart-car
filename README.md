# STM32 智能小车 (STM32 Smart Car)

基于 **STM32F103RC** 的多功能智能小车项目，支持蓝牙遥控、WiFi 遥控、红外循迹、超声波避障等多种工作模式，并配备 128×160 TFT-LCD 显示屏和一款恐龙跳跃小游戏。

---

## 项目概述

本项目以 STM32F103RC 为主控芯片，通过 Keil MDK (ARMCC V5.06) 开发，集成了多种传感器和通信模块，实现了一台具备多种运行模式的智能小车。用户可通过按键循环切换模式，通过 LCD 屏幕显示当前状态图标。

### 工作模式

| 模式 | 名称 | 说明 |
|------|------|------|
| 0 | WAIT (待机) | 待机状态，屏幕显示等待图标 |
| 1 | DODGE (避障) | 超声波传感器检测障碍物并自动规避 |
| 2 | TARK (循迹) | 5 路红外传感器循迹行驶 |
| 3 | Blue (蓝牙) | 通过蓝牙 (USART2) 接收手机指令遥控 |
| 4 | WIFI (WiFi) | 通过 WiFi 模块 (USART3) 接收指令遥控（含舵机控制） |

---

## MCU 配置

- **型号**: STM32F103RC (ARM Cortex-M3)
- **主频**: 72MHz (HSE 8MHz 外部晶振 ×9 PLL)
- **Flash**: 256KB
- **SRAM**: 48KB
- **开发环境**: Keil MDK uVision V5.06
- **固件包**: Keil.STM32F1xx_DFP.2.4.0

---

## 引脚定义

### GPIOA

| 引脚 | 功能 | 模式 |
|------|------|------|
| PA0 | KEY (模式切换按键) | 上拉输入 |
| PA2 | USART2_TX (蓝牙) | 复用开漏输出 |
| PA3 | USART2_RX (蓝牙) | 浮空输入 |
| PA4 | LCD_BL (背光) | 推挽输出 |
| PA5 | LCD_CS (片选) | 推挽输出 |
| PA6 | TIM3_CH1 (电机 LF PWM) | 复用推挽输出 |
| PA7 | TIM3_CH2 (电机 LF PWM) | 复用推挽输出 |
| PA8 | TIM1_CH1 (舵机 1) | 复用推挽输出 |
| PA9 | USART1_TX (调试串口) | 复用开漏输出 |
| PA10 | USART1_RX (调试串口) | 浮空输入 |
| PA11 | TIM1_CH4 (舵机 2) | 复用推挽输出 |
| PA12 | LCD_DC (数据/命令) | 推挽输出 |
| PA15 | BEEP (蜂鸣器) | 推挽输出 |

### GPIOB

| 引脚 | 功能 | 模式 |
|------|------|------|
| PB0 | TIM3_CH3 (电机 RB PWM) | 复用推挽输出 |
| PB1 | TIM3_CH4 (电机 RB PWM) | 复用推挽输出 |
| PB6 | TIM4_CH1 (电机 LB PWM) | 复用推挽输出 |
| PB7 | TIM4_CH2 (电机 LB PWM) | 复用推挽输出 |
| PB8 | TIM4_CH3 (电机 RF PWM) | 复用推挽输出 |
| PB9 | TIM4_CH4 (电机 RF PWM) | 复用推挽输出 |
| PB10 | USART3_TX (WiFi) | 复用开漏输出 |
| PB11 | USART3_RX (WiFi) | 浮空输入 |
| PB12 | LCD_RES (复位) | 推挽输出 |
| PB13 | SPI2_SCK | 复用推挽输出 |
| PB14 | US_TRIG (超声波 Trig) | 推挽输出 |
| PB15 | SPI2_MOSI | 复用推挽输出 |

### GPIOC

| 引脚 | 功能 | 模式 |
|------|------|------|
| PC0 | LED1 (指示灯) | 推挽输出 |
| PC1 | LED2 (指示灯) | 推挽输出 |
| PC2 | LED3 (指示灯) | 推挽输出 |
| PC6 | US_ECHO (超声波 Echo/EXTI) | 下拉输入 |
| PC7 | IR_OUT1 (循迹传感器 1) | 浮空输入 |
| PC8 | IR_OUT2 (循迹传感器 2) | 浮空输入 |
| PC9 | IR_OUT3 (循迹传感器 3) | 浮空输入 |
| PC10 | IR_OUT4 (循迹传感器 4) | 浮空输入 |
| PC11 | IR_OUT5 (循迹传感器 5) | 浮空输入 |

---

## 外设配置

### 定时器

| 定时器 | 通道 | 用途 | 参数 |
|--------|------|------|------|
| TIM1 | CH1 (PA8), CH4 (PA11) | 舵机 PWM (50Hz) | 周期 20000, 预分频 72-1 |
| TIM3 | CH1~CH4 | 电机 PWM (1kHz) | 周期 1000-1, 预分频 72-1 |
| TIM4 | CH1~CH4 | 电机 PWM (1kHz) | 周期 1000-1, 预分频 72-1 |

### 串口

| 串口 | 用途 | 波特率 | 引脚 |
|------|------|--------|------|
| USART1 | 调试输出 (printf) | 9600 | PA9 (TX), PA10 (RX) |
| USART2 | 蓝牙模块 (BLE) | 9600 | PA2 (TX), PA3 (RX) |
| USART3 | WiFi 模块 | 9600 | PB10 (TX), PB11 (RX) |

### SPI

| SPI | 用途 | 参数 |
|-----|------|------|
| SPI2 | LCD (ST7735S, 128×160) | 主模式, CPOL=High, CPHA=2Edge, 分频=2 |

### 外部中断

| 中断线 | 引脚 | 用途 |
|--------|------|------|
| EXTI Line6 | PC6 | 超声波 Echo 上升/下降沿触发测距 |

### 数据通信协议（蓝牙/WiFi）

采用统一协议格式：`AA 55 [CMD] [OPT]`

**电机指令** (CMD):

| 命令 | 动作 |
|------|------|
| 0x00 | 停止 |
| 0x01 | 前进 |
| 0x02 | 后退 |
| 0x03 | 左转 |
| 0x04 | 右转 |

**舵机指令** (CMD, WiFi 模式下发送字节 4):

| 命令 | 动作 |
|------|------|
| 0x05 | 停止转动 |
| 0x06 | 舵机上转 |
| 0x07 | 舵机下转 |
| 0x08 | 舵机左转 |
| 0x09 | 舵机右转 |

---

## 项目目录

```
26-stm32-Car/
├── README.md              # 本文件
├── lib/                   # STM32 标准外设库
│   ├── inc/               # 库头文件
│   └── src/               # 库源文件
├── startup/               # 启动文件
│   └── startup_stm32f10x_hd.s
├── user/                  # 用户应用程序
│   ├── main.c             # 主程序入口
│   ├── system_stm32f10x.c # 系统时钟配置
│   ├── system_stm32f10x.h
│   ├── stm32f10x_conf.h   # 外设头文件配置
│   ├── stm32f10x_it.c     # 中断服务函数
│   ├── stm32f10x_it.h
│   ├── api/               # 功能模块 API
│   │   ├── motor.c/h      # 电机驱动 (4路PWM)
│   │   ├── steer.c/h      # 舵机控制 (2路PWM)
│   │   ├── TRIG.c/h       # 超声波测距 & 避障
│   │   ├── tk.c/h         # 红外循迹 (5路)
│   │   ├── ble.c/h        # 蓝牙通信
│   │   ├── wifi.c/h       # WiFi 通信
│   │   ├── led.c/h        # LED 指示灯
│   │   ├── beep.c/h       # 蜂鸣器
│   │   ├── key.c/h        # 按键扫描
│   │   ├── delay.c/h      # 延时 & 系统滴答定时器
│   │   ├── usart.c/h      # 调试串口 (printf)
│   │   ├── usart_NVIC.c/h # USART NVIC 配置
│   │   ├── usart_NUIV.c/h # (预备串口)
│   │   ├── game1.c/h      # 恐龙跳跃小游戏
│   │   └── platform_config.h
│   └── LCD/               # LCD 显示屏
│       ├── lcd.c/h        # ST7735S 驱动
│       ├── spi.c/h        # SPI2 通信
│       ├── lcdfont.h      # 字库 (ASCII + 中文)
│       ├── step1.c        # 启动步骤图
│       ├── pic.c          # 图片资源
│       ├── three_gods.c   # 启动画面图
│       ├── tark.c         # 循迹模式图标
│       ├── dodge.c        # 避障模式图标
│       ├── blue.c         # 蓝牙模式图标
│       ├── wait.c         # 待机模式图标
│       └── wifi.c         # WiFi 模式图标
└── project/               # Keil MDK 工程文件
    ├── zzuli.uvprojx      # 工程文件
    ├── zzuli.uvguix.*     # 用户配置
    ├── Objects/           # 编译目标 (.o, .sct, .crf, .d)
    ├── RTE/               # 运行时环境配置
    └── DebugConfig/       # 调试配置
```

---

## 注意事项

1. **晶振频率**: 系统时钟配置为 72MHz，基于 8MHz 外部晶振 (HSE) 9 倍频。如果使用不同频率的晶振，需修改 `system_stm32f10x.c` 中的 PLL 倍频系数。
2. **SWJ 禁用**: 蜂鸣器初始化 (`beep.c`) 中调用了 `GPIO_PinRemapConfig(GPIO_Remap_SWJ_Disable, ENABLE)`，该操作会禁用 SWD/JTAG 调试接口以复用 PA15 为 GPIO。调试时需注意，如需保留调试功能请调整引脚分配。
3. **超声波避障**: 实测代码 (`TRIG.c`) 中 `Dodge()` 使用简单的三级距离判断（<20cm 后退、20~40cm 转弯、≥40cm 前进）。文件末尾有一段注释的更完善的避障算法（含多级距离处理、多采样平均、紧急转向），可按需替换。
4. **循迹传感器**: 5 路红外传感器安装时需保持 OUT1~OUT5 从右到左顺序排列，与代码中的 `TK_GET` 宏定义一致。
5. **蓝牙/WiFi 波特率**: 通信波特率固定为 9600，默认数据格式 8N1。模块需预先配置为相同参数。
6. **舵机控制**: 舵机 PWM 周期为 20ms (50Hz)，脉冲宽度 500~2500μs 对应 0°~180°，映射公式为 `OC_Value = 11 × angle + 500`。
7. **LCD 电源**: LCD 初始化完成后需等待 120ms 以上（`Delay_ms(120)`），这是 ST7735S 数据手册要求的 Sleep Out 后的等待时间。
8. **恐龙游戏**: `game1.c` 实现了一款恐龙跳跃游戏，在 `Dinosaur_Game()` 中为死循环，需配合特定调用方式使用。

---

## License

本项目为个人学习/开源项目，仅供参考。
