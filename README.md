# Led-Water-Light

**基于 STM32F103C8T6 + MPU6050 + MAX7219 的倾斜感应点阵**

![MCU](https://img.shields.io/badge/MCU-STM32F103C8T6-blue)
![Toolchain](https://img.shields.io/badge/Keil-MDK%205%20%2F%20AC5-orange)
![Library](https://img.shields.io/badge/SPL-3.5.0-green)
![Language](https://img.shields.io/badge/C-99-lightgrey)

把开发板往哪边倾斜，8×8 点阵上的那颗灯就往哪边滚；旁边的 0.96 寸 OLED 实时显示 MPU6050 的六轴原始值。

> 仓库名沿用了模板时期的“流水灯”，**当前固件里并没有流水灯效果**——真正跑的是“倾斜感应小球”。这一点在下面的[工作原理](#工作原理)里有完整说明。

---

## 目录

- [功能特性](#功能特性)
- [硬件清单](#硬件清单)
- [接线表](#接线表)
- [快速开始](#快速开始)
- [目录结构](#目录结构)
- [工作原理](#工作原理)
- [参数调优](#参数调优)
- [主要接口](#主要接口)
- [已知限制与改进方向](#已知限制与改进方向)
- [学习笔记](#学习笔记)
- [致谢](#致谢)

---

## 功能特性

- **倾斜感应**：用三轴加速度判断板子姿态，映射成 8×8 网格坐标，点阵上亮一颗“随倾斜滚动的小球”。
- **软件 I2C**：MPU6050（PB10/PB11）与 SSD1306 OLED（PB8/PB9）都走 GPIO 位操作实现的软件 I2C，不占用硬件 I2C 外设。
- **软件 SPI**：MAX7219 走三线位操作（PB12/PB13/PB14），时序为 SPI Mode 0。
- **数据调理链**：一阶低通滤波 → 线性映射 → 静止死区 → 边界钳位，四步都带可调参数。
- **OLED 实时显示**：四行十六列，显示加速度与陀螺仪的 16 位原始 LSB 值。
- **纯标准外设库**：STM32F10x SPL 3.5.0，无 HAL、无 RTOS，`main.c` 一个文件装下全部业务逻辑，适合教学与答辩。

---

## 硬件清单

| 器件 | 型号 / 规格 | 说明 |
| --- | --- | --- |
| MCU | STM32F103C8T6（Blue Pill 类） | Cortex-M3，64 KB Flash / 20 KB RAM，HSE 8 MHz → PLL ×9 → **72 MHz** |
| 姿态传感器 | MPU6050（GY-521 模块常见） | 三轴加速度 + 三轴陀螺 + 温度，I2C 地址 `0x68`（写 `0xD0`） |
| 点阵 | MAX7219 + 8×8 LED 模块 | 16 位串行接口，本质是“移位寄存器 + 恒流驱动” |
| 显示屏 | SSD1306 OLED 128×64 | I2C 接口（模块地址 `0x78`），4 行 × 16 列，8×16 字库 |
| 下载器 | ST-Link V2 | SWD 两线下载与调试 |

---

## 接线表

| STM32 引脚 | 外设 | 功能 | 模式 | 备注 |
| --- | --- | --- | --- | --- |
| PB8 | OLED | SCL | 开漏输出（软件 I2C） | 模块自带上拉或外接 4.7 kΩ |
| PB9 | OLED | SDA | 开漏输出（软件 I2C） | 同上 |
| PB10 | MPU6050 | SCL | 开漏输出（软件 I2C） | **必须**上拉 |
| PB11 | MPU6050 | SDA | 开漏输出（软件 I2C） | **必须**上拉 |
| PB12 | MAX7219 | CS / LOAD | 开漏输出 | 低电平选中 |
| PB13 | MAX7219 | CLK | 开漏输出 | 空闲低电平 |
| PB14 | MAX7219 | DIN | 开漏输出 | 代码里宏名是 `MISO_Pin`，实为**数据输出** |
| 3.3 V / GND | 全部模块 | 供电 / 地 | — | **三块模块必须共地** |

> I2C 两根线是开漏结构，没有上拉电阻会出现“有时通、有时不通”的玄学现象；供电不足时 OLED 会花屏或整屏不亮。

---

## 快速开始

### 1. 工具链

- **Keil MDK 5.x** + **ARM Compiler 5（AC5，V5.06）**。工程中 `uAC6 = 0`，用 AC6 打开会直接报错；只有 AC6 时请在 `Options for Target → Target → ARM Compiler` 里切回 `Use default compiler version 5`（需单独安装 AC5）。
- STM32F10x 标准外设库 **3.5.0**（已随仓库提供，位于 `流水灯/Library/`）。

### 2. 编译

```text
打开   流水灯/Project.uvprojx
确认   Device = STM32F103C8
确认   Include Paths = .\Hardware;.\Library;.\start;.\System;.\User
确认   Define = USE_STDPERIPH_DRIVER
编译   Project → Build Target（F7）
```

产物在 `流水灯/Objects/Project.axf`（`Objects/` 与 `Listings/` 已在 `.gitignore` 中忽略，重新编译即可生成）。

### 3. 烧录

- `Options for Target → Debug` 选择 **ST-Link Debugger**，`Settings → Flash Download` 勾选 **Reset and Run**；
- 连接 SWD（SWDIO / SWCLK / GND / 3.3 V），按 `F8` 下载。

### 4. 上电现象

1. OLED 先清屏，随后出现 `ACCEL_X/Y/Z`、`GYRO_X/Y/X` 六行数字（第三行陀螺仪是笔误，见[已知限制](#已知限制与改进方向)）；
2. 点阵中央点亮一颗灯；
3. 板子向某侧倾斜，灯向同侧滚动；接近水平时锁在中点（死区约 2.4°）；倾斜超过约 45° 后停在边缘（钳位）。

> **时钟提醒**：`system_stm32f10x.c` 打开 `SYSCLK_FREQ_72MHz`，`HSE_VALUE = 8000000`。工程属性里的 `CLOCK(12000000)` 是模板残留，**只影响仿真器的外设时钟换算，不影响编译产物**，不用改。

---

## 目录结构

```text
Led-Water-Light/
├── README.md                 ← 本文件
├── .gitignore
└── 流水灯/                    ← Keil 工程根目录
    ├── Project.uvprojx       ← Keil 工程（AC5 / Level 1 优化）
    ├── 学习笔记.md            ← 1141 行完整技术笔记（强烈建议先读）
    ├── start/                ← 启动文件、CMSIS、system_stm32f10x.c
    ├── Library/              ← STM32F10x 标准外设库 3.5.0
    ├── User/
    │   ├── main.c            ← 全部业务逻辑
    │   ├── stm32f10x_it.c    ← 仅默认空中断服务函数
    │   └── stm32f10x_conf.h
    ├── System/
    │   └── Delay.c/.h        ← SysTick 微秒/毫秒/秒延时
    └── Hardware/
        ├── MyI2C.c/.h        ← 软件 I2C（位操作）
        ├── MPU6050.c/.h      ← 传感器寄存器读写
        ├── MySPI.c/.h        ← 软件 SPI（Mode 0）
        ├── MAX7219.c/.h      ← 点阵驱动
        ├── OLED.c/.h + OLED_Font.h
        └── PWM / Servo / LED / Key / Encoder / Timer   ← 模板遗产，本版本未调用
```

> `Hardware/` 里后 6 组驱动编译进了工程但**从未被调用**，详见[已知限制](#已知限制与改进方向)中的 PB11 引脚冲突。

---

## 工作原理

### 数据流

```text
   ┌──────────┐   软件 I2C     ┌────────────────┐   软件 SPI    ┌──────────┐
   │ MPU6050  │ ─────────────▶ │                │ ────────────▶ │ MAX7219  │
   │ 加速度   │  PB10 / PB11   │ STM32F103C8T6  │  PB12/13/14   │ 8×8 点阵 │
   │ 陀螺仪   │  6 次读/轮     │    72 MHz      │  16 bit × 8   │ 一颗灯   │
   └──────────┘                │                │               └──────────┘
                               │                │   软件 I2C    ┌──────────┐
                               │                │ ────────────▶ │ SSD1306  │
                               └────────────────┘  PB8 / PB9    │  OLED    │
                                                               └──────────┘
```

### 数据处理链（`main.c` 核心）

原始值 → 一颗灯的完整流水线，每一步都可单独调参：

```c
/* ① 一阶低通：新值占 1/4，抑制手抖与电机振动 */
ACCEL_X_f = (ACCEL_X_f * 3 + ACCEL_X) / 4;
ACCEL_Y_f = (ACCEL_Y_f * 3 + ACCEL_Y) / 4;

/* ② 线性映射到 0~7；X 取反号是为了“球往低处滚” */
x = 4 - ACCEL_X_f / TILT_DIV;   /* TILT_DIV = 2048 */
y = 4 + ACCEL_Y_f / TILT_DIV;

/* ③ 死区：接近水平时锁在中间，避免抖成一片 */
if (ACCEL_X_f > -DEAD_ZONE && ACCEL_X_f < DEAD_ZONE) x = 4;  /* DEAD_ZONE = 350 */
if (ACCEL_Y_f > -DEAD_ZONE && ACCEL_Y_f < DEAD_ZONE) y = 4;

/* ④ 钳位：倾斜超过 90° 时不越界写崩数组 */
if (x < 0) x = 0;  if (x > 7) x = 7;
if (y < 0) y = 0;  if (y > 7) y = 7;
```

量纲换算（`ACCEL_CONFIG = 0x08` → ±4 g，**8192 LSB/g**）：

| 参数 | 数值 | 物理含义 |
| --- | --- | --- |
| `TILT_DIV` | 2048 LSB | 每格对应 **0.25 g**，≈ **14.5°** 倾角（`asin(0.25)`） |
| 满屏 4 格 | 8192 LSB | 1 g ≈ **45°** 时到边缘（`TILT_DIV × 4`） |
| `DEAD_ZONE` | 350 LSB | ≈ **2.4°** 的静止死区 |

### MAX7219 点灯

`MAX7219_Led_On(x, y)` 的做法是**每次都把 8 行完整写一遍**：目标行写 `0x80 >> x`，其余 7 行写 `0x00`。这样“清屏 + 点亮”一次完成，不需要额外的清屏命令。

```c
for (i = 0; i < 8; i++)                       /* 8 行全写一遍，天然清屏 */
    MAX7219_WriteReg(0x01 + i, (i == y) ? (0x80 >> x) : 0x00);
```

每帧 8 次寄存器写 × 16 位 = 128 个 SPI 时钟；在 72 MHz 位操作下耗时远小于一轮 I2C。

---

## 参数调优

| 想改的效果 | 改哪里 | 怎么改 |
| --- | --- | --- |
| 更灵敏 / 更迟钝 | `main.c` 的 `TILT_DIV` | 调小更灵敏（如 1024 每格 0.125 g），调大更迟钝（如 4096 每格 0.5 g） |
| 静止时别抖 | `main.c` 的 `DEAD_ZONE` | 调大死区更大（如 500 ≈ 3.5°），调小更跟手 |
| 跟手更快 / 更稳 | 低通系数 `3/4` | 改 `(ACCEL_X_f * 1 + ACCEL_X) / 2` 更跟手但更抖；`* 7 / 8` 更稳但更迟滞 |
| 小球方向反了 | 映射行的符号 | 改 `4 - ...` 与 `4 + ...` 的正负号，或对调 X/Y |
| 点阵太亮 / 太暗 | `MAX7219.c` 的 `Intensity` | `0x00`~`0x0F`，当前 `0x03`（3/15） |
| 帧率更高 | `main.c` 的 `Delay_ms(20)` | 调小，但注意一帧真实耗时已约 36 ms（见下） |
| 量程/带宽 | `main.c` 的 `ACCEL_CONFIG` / `GYRO_CONFIG` / `CONFIG` | ±2/4/8/16 g、±250/500/1000/2000 °/s、DLPF 带宽 |

---

## 主要接口

| 函数 | 文件 | 作用 |
| --- | --- | --- |
| `MPU6050_Init(&cfg)` | `MPU6050.c` | 软复位（`0x80`）+ 延时 100 ms + 写 6 个配置寄存器 |
| `MPU6050_ReadData(addr)` | `MPU6050.c` | 读单个 16 位有符号量（2 字节，高字节在前） |
| `MPU6050_WriteReg / ReadReg` | `MPU6050.c` | 单寄存器读写 |
| `MyI2C_Init / Start / Stop / SendByte / ReceiveByte / SendACK / ReceiveACK` | `MyI2C.c` | 软件 I2C 全部位操作 |
| `MySPI_Init / Start / Stop / SendByte` | `MySPI.c` | 软件 SPI（Mode 0，MSB first） |
| `MAX7219_Init()` | `MAX7219.c` | 配置译码模式/亮度/扫描行数/退出关断，并清屏 |
| `MAX7219_Led_On(x, y)` | `MAX7219.c` | 在 `(x, y)` 点亮一颗灯，同时清掉其余行 |
| `OLED_Init / Clear / ShowChar / ShowString / ShowNum / ShowSignedNum` | `OLED.c` | SSD1306 驱动 |
| `Delay_us / Delay_ms / Delay_s` | `Delay.c` | SysTick 阻塞延时 |

---

## 已知限制与改进方向

按“改动小、收益大”排序，详细推导与代码见 [`流水灯/学习笔记.md`](<流水灯/学习笔记.md>) 第 8、9 章。

### 功能正确性

- **[P0] 陀螺仪第三行显示笔误**：`OLED_ShowSignedNum(3, 9, GYRO_X, 6)` 应为 `GYRO_Z`，导致 `GYRO_Z` 读出来却从未显示。
- **[P0] 传感器离线时“假正常”**：整条 I2C 链路不检查 ACK，也不读 `WHO_AM_I`；MPU6050 没接时 `ReadData` 返回 `0xFFFF`，程序照常运行、点阵停在中心、OLED 显示一堆 `-1`，完全不报错。
- **[P1] 六个量不是同一时刻**：`MPU6050_ReadData` 每次只读 2 字节，主循环调 6 次，六个值分布在约 8.5 ms 的时间窗内。若要做姿态解算或 1 g 校验，应从 `0x3B` 起**突发读 14 字节**。

### 性能

- **实际帧率约 28 Hz**，而非注释里的 50 Hz：6 次 I2C 读 ≈ 8.5 ms + OLED 刷 36 字符 ≈ 7 ms + `Delay_ms(20)`，一帧约 **36 ms**。
- **OLED 每帧重刷相同内容**：数值不变时像素也完全一样，却仍然逐位发送 576 字节（约占一帧的 1/5）。加一行“值变了才刷”的脏检查即可省掉。
- **全阻塞架构**：I2C 每位死等 10 µs、延时死等 20 ms，CPU 约 95% 时间空转；想要真正 50 Hz 需换成非阻塞节拍（`SysTick` 计数 + 到点执行）。

### 可移植性

- **`Delay.c` 写死 72 MHz**：`SysTick->LOAD = 72 * xus`，换主频后所有延时会等比例失真；建议改成 `SystemCoreClock / 1000000 * xus`。
- **`int8_t x, y` 依赖钳位**：映射过程中会短暂出现负值，安全性完全由那四行 `if` 保证；删掉钳位后 `0x80 >> x` 是未定义行为。
- **软件 SPI 用开漏输出**：靠外部/内部上拉拉高，边沿较缓；点阵时钟线改推挽输出可提升时序裕量与抗干扰能力。

### ⚠️ 引脚冲突（最容易踩的雷）

`Hardware/Key.c` 把 **PB11** 配置为上拉输入，而 PB11 正是 MPU6050 的 SDA。目前 `Key_Init()` 未被调用所以相安无事，**一旦有人“顺手”加上按键功能，I2C 会立即失效**，现象是“传感器数据变成 0 / 不再更新”，极难联想到是引脚被抢。

处理方式任选其一：删除未使用的 `Key.c` / `Encoder.c`；把按键改到 PB5/PB6 等空闲脚；或在 `Key_Init()` 顶部加注释警示。

---

## 学习笔记

[`流水灯/学习笔记.md`](<流水灯/学习笔记.md>) 是本项目的完整技术文档（约 1141 行），内容包括：

1. 项目全景、硬件清单、接线表、工程配置
2. 主循环与实时性：一帧到底要多久（逐项耗时估算）
3. MPU6050 寄存器、量程、原始值换算与读时序
4. 软件 I2C 时序与 ACK 处理
5. **数据处理链完整推导**：滤波 → 映射 → 死区 → 钳位
6. MAX7219 + 软件 SPI：16 位通信格式与 Mode 0 时序
7. OLED 页地址、列地址与命令/数据控制字节
8. 设计与踩坑（含 PB11 冲突、`int16_t` 拼装、假正常等）
9. P0/P1/P2 改进建议（带可直接替换的代码）
10. 进阶：互补滤波与真正的倾角
11. 调试排错手册
12. 自测题 + 常量/函数/引脚速查附录

建议阅读顺序：**第 5 章（数据链）→ 第 2 章（实时性）→ 第 8 章（踩坑）**，这三章决定了你对整个工程的理解深度。

---

## 致谢

- STM32F10x 标准外设库 3.5.0 —— STMicroelectronics
- OLED 驱动与工程模板 —— 江协科技（B 站 STM32 入门教程）
- MPU6050 / MAX7219 数据手册 —— TDK InvenSense / Maxim Integrated

> 代码中 `/**此部分由AI生成 START**/` 与 `/**此部分由AI生成 END**/` 之间标注的是相对模板新增的部分，主要用于答辩时区分“基础驱动”与“本人设计”。
