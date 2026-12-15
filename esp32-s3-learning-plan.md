# ESP32-S3-N16R8 学习路线与 12 周计划

> 基于你手上的 **ESP32-S3-N16R8**（16MB Flash + 8MB PSRAM）制定
> 面向有 Arduino 基础、做过 autoVegetable、正在学习智能硬件 / Home Assistant 的学习者

| 项目 | 内容 |
|---|---|
| 更新日期 | 2026-12-10 |
| 硬件 | ESP32-S3-N16R8（16MB Flash / 8MB PSRAM） |
| 前置经验 | Arduino、汽车仪表 MCU、树莓派 + UNO 的 autoVegetable 项目 |
| 目标 | 从 Arduino 过渡到 ESP-IDF / RTOS / ESPHome / HA，具备独立做智能硬件节点的能力 |
| 节奏 | 12 周核心 + 4–8 周可选进阶；每周 5–8 小时 |
| 原则 | 项目驱动、一块板、每阶段有可演示的交付物 |

---

## 0. 先了解你的板子：ESP32-S3-N16R8

### 0.1 N16R8 是什么意思

| 标记 | 含义 |
|---|---|
| **N16** | 16MB Flash（存放固件、文件系统、模型） |
| **R8** | 8MB PSRAM（外部伪静态 RAM，放帧缓冲、AI 张量、大缓冲） |

芯片本身还有：

| 项目 | 规格 |
|---|---|
| CPU | 双核 Xtensa LX7 @ 240MHz |
| SRAM | 512KB 片上 SRAM |
| ROM | 384KB |
| 无线 | Wi-Fi 4（2.4GHz）+ BLE 5 |
| USB | 原生 USB OTG / USB Serial-JTAG |
| GPIO | 最多 45 个（具体看开发板引出） |
| AI | int8/int16 向量指令（无 NPU） |
| 摄像头 | 支持 DVP 并口摄像头（无 MIPI CSI） |

### 0.2 N16R8 适合做什么

- Wi-Fi / BLE 传感器节点；
- 继电器 / 电机 / 灯控；
- MQTT → Home Assistant；
- ESPHome 设备；
- 摄像头 / 图像分类 / TinyML（需要摄像头板或转接）；
- 学习 FreeRTOS / ESP-IDF / Zephyr。

### 0.3 不适合做什么

- 跑 Linux（没有 MMU，512KB SRAM）；
- 跑大模型 / LLM；
- 高分辨率多路视频；
- 硬实时电机控制（需要外部 MCU/驱动器配合）。

### 0.4 N16R8 的引脚坑（先记住）

| 引脚/区域 | 用途 | 注意 |
|---|---|---|
| **GPIO35 / 36 / 37** | Octal PSRAM 总线 | **不要当普通 GPIO 用** |
| **GPIO26–32** | Flash | 不要用 |
| **GPIO19 / 20** | USB D- / D+ | 用原生 USB 时不要占用 |
| **GPIO0 / 3 / 45 / 46** | Strapping 引脚 | 上电时不要被外部电路拉错电平 |
| **ADC2（GPIO11–20）** | ADC | Wi-Fi 开启时可能受限；优先用 **ADC1（GPIO1–10）** |

> 具体以你的开发板丝印和 ESP32-S3 数据手册为准。

---

## 1. 路线设计：一条主线，三个方向

### 1.1 主线项目：Smart Garden Node（智能菜园节点）

用你熟悉的 autoVegetable 做影子项目，一块板从 v1 做到 v5：

| 版本 | 技术栈 | 功能 | 对应你过去的东西 |
|---|---|---|---|
| **v1** | Arduino | 读温湿度/土壤/光照，OLED 显示，按钮控制继电器 | UNO + 传感器 |
| **v2** | Arduino + Wi-Fi/MQTT | 数据上 MQTT，HA 能看到，能远程开关 | 树莓派上位机 + UDP |
| **v3** | Arduino + FreeRTOS | 多任务：采集、网络、控制分开 | 规则引擎的实时化 |
| **v4** | ESP-IDF | 用官方 SDK 重写，NVS 配置、事件循环、OTA | 产品级固件 |
| **v5** | ESPHome + HA | YAML 固件 + HA 自动化/仪表盘 | autoVegetable 的现代版 |
| **v6（可选）** | ESP-IDF + Camera/AI | 摄像头、图像分类、TinyML | 进阶 |

### 1.2 三个方向（按兴趣选）

| 方向 | 重点周 | 适合 |
|---|---|---|
| **A. HA / ESPHome 路线** | 第 1–7 周 + 第 12 周 | 想快速做智能家居、接 HA |
| **B. 底层 / RTOS 路线** | 第 1–4 周 + 第 8–11 周 | 想学 FreeRTOS / ESP-IDF / 产品固件 |
| **C. 视觉 / AI 路线** | 第 1–7 周 + 第 12 周 + 可选 13–16 周 | 想做摄像头 / TinyML |

> 建议先走 A，建立成就感；再补 B；最后玩 C。

### 1.3 学习原则

1. **项目驱动**：每学一个概念，做一个能演示的东西。
2. **一块板**：不要同时开多块板/多个框架。
3. **先跑通，再优化**：先让灯亮、数据通，再谈架构。
4. **写笔记**：接线、坑、参数、代码片段都记下来。
5. **用 Git**：代码、配置、笔记版本化。

---

## 2. 环境搭建（第 0 周，1–3 天）

### 2.1 你的环境：Windows 本地 + 远程 Linux + 板子在身边

建议：

- **烧录/串口/调试放在 Windows 本地**（板子 USB 在 Windows）；
- **代码/笔记可以放 Git**，远程 Linux 用来跑 CI/备份；
- 如果你想用 Linux 工具链：**WSL2 + usbipd-win**（把 USB 转发给 WSL2）。

> 不建议把 USB 透传到远程 Linux 做日常烧录；不稳定。

### 2.2 方案 A：Arduino IDE（最快上手）

1. 安装 **Arduino IDE 2.x**；
2. 开发板管理器安装 **esp32 by Espressif Systems**；
3. 选择 **ESP32S3 Dev Module**；
4. 关键设置：

| 设置 | 值 |
|---|---|
| Board | ESP32S3 Dev Module |
| Flash Size | **16MB (128Mb)** |
| PSRAM | **OPI PSRAM** |
| Partition Scheme | 选带 OTA 的 16MB 方案（实验可用 Huge APP） |
| USB CDC On Boot | **Enabled**（原生 USB 时） |
| CPU Frequency | 240MHz |
| Flash Mode | QIO 80MHz |
| Upload Speed | 921600（不稳就 460800） |

5. 烧录测试：

```cpp
void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
}
```

> 如果板子有两个 USB 口：一个是 USB-UART（COM），一个是原生 USB（USB CDC）。烧录时选对端口；找不到就装 CP2102/CH340 驱动，或换数据线。

### 2.3 方案 B：PlatformIO（推荐给稍大项目）

`platformio.ini`：

```ini
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
board_build.flash_size = 16MB
board_build.arduino.memory_type = qio_opi
board_build.partitions = default_16MB.csv
build_flags = -DBOARD_HAS_PSRAM
monitor_speed = 115200
```

要点：

- `qio_opi` = QIO Flash + **OPI PSRAM**（N16R8 必须）；
- `default_16MB.csv` 用 16MB 分区；
- `-DBOARD_HAS_PSRAM` 让库知道有 PSRAM。

### 2.4 方案 C：ESP-IDF（第 10 周再上）

1. Windows 安装 **VS Code + ESP-IDF 插件**；
2. 插件向导安装 ESP-IDF + 工具链（选 v5.5.x 或 v6.x）；
3. **ESP-IDF: Configure ESP-IDF extension** → Express Install；
4. 选目标 `esp32s3`；
5. 项目配置：
   - Flash size 16MB；
   - PSRAM 开启，模式 **Octal**；
   - Partition table 选 16MB 方案。

```bash
idf.py set-target esp32s3
idf.py menuconfig
idf.py build
idf.py -p COMx flash monitor
```

### 2.5 方案 D：ESPHome（第 12 周）

```yaml
esphome:
  name: esp32s3-node

esp32:
  board: esp32-s3-devkitc-1
  framework:
    type: esp-idf
  flash_size: 16MB

psram:
  mode: octal
  speed: 80MHz

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

logger:
api:
ota:
  - platform: esphome
```

> ESPHome 编译建议在 PC 上做，OTA 到板子；不要在树莓派 3B 上编译。

### 2.6 第 0 周检查清单

- [ ] 能编译并烧录 Blink
- [ ] 串口能看到日志
- [ ] 能扫描 Wi-Fi（`WiFi.scanNetworks()`）
- [ ] 能运行 I2C 扫描，看到 OLED 地址（常见 `0x3C`）
- [ ] 知道自己的板子有哪些引脚可用/不可用
- [ ] 代码已放进 Git

---

## 3. 12 周核心计划（每周 5–8 小时）

| 周 | 阶段 | 目标 | 主要任务 | 交付物 / 检查点 |
|---|---|---|---|---|
| 1 | Arduino 基础 | GPIO、串口、按钮、millis | Blink、按钮消抖、非阻塞闪灯 | 不抄教程写出按钮控制 LED |
| 2 | 模拟与 PWM | ADC、PWM、传感器 | 电位器调光、光照/土壤模拟量 | 能解释 ADC 分辨率与 PWM 占空比 |
| 3 | 总线 | I2C / SPI / UART | OLED、BME280/DHT22、串口传感器 | I2C 扫描 + OLED 显示温湿度 |
| 4 | 项目 v1 | 综合 | 多传感器 + OLED + 继电器 + 按钮 | Smart Garden Node v1 可演示 |
| 5 | Wi-Fi | STA、HTTP、NTP | Wi-Fi 连接、NTP 对时、HTTP GET | 串口打印网络时间/天气 API |
| 6 | MQTT | 发布/订阅、JSON | MQTT 上报、命令订阅、HA 接入 | HA 能看到实体并控制继电器 |
| 7 | OTA/配置 | OTA、mDNS、NVS | 无线升级、`esp32.local`、保存配置 | 不插 USB 也能升级固件 |
| 8 | FreeRTOS 基础 | 任务、队列、优先级 | 采集任务/网络任务/控制任务 | 生产者-消费者队列 demo |
| 9 | FreeRTOS 进阶 | 信号量、互斥、事件组、看门狗 | 多任务共享 I2C/状态 | v3 多任务节点稳定运行 |
| 10 | ESP-IDF 基础 | 工程结构、CMake、menuconfig | Hello World、GPIO、组件 | 能用 ESP-IDF 点灯/读传感器 |
| 11 | ESP-IDF 进阶 | Wi-Fi/MQTT/NVS/esp_timer | 重写 v2 节点 | v4 ESP-IDF 节点可 OTA |
| 12 | ESPHome + HA | YAML、实体、自动化 | ESPHome 版节点 + HA 灌溉自动化 | v5 最终演示 + 文档 |

### 可选进阶（第 13 周以后）

| 周 | 主题 | 内容 |
|---|---|---|
| 13–14 | 摄像头 | OV2640/OV5640、CameraWebServer、JPEG 流 |
| 15–16 | TinyML | ESP-DL / TFLite Micro / Edge Impulse 简单分类 |
| 17–20 | Zephyr | devicetree、Kconfig、west、线程、GPIO/I2C |
| 21+ | 产品化 | PCB、电源、EMC、OTA、安全、fail-safe |

---

## 4. 每周详细任务

### 第 1 周：Arduino 基础

**概念**

- GPIO 输入/输出、上拉/下拉；
- `millis()` 非阻塞；
- 按钮消抖；
- 串口调试。

**动手**

1. Blink；
2. 按钮控制 LED；
3. 用 `millis()` 做两个不同频率的闪灯；
4. 串口打印按钮状态。

**检查点**

- 不看教程写出按钮 + LED；
- 能解释 `delay()` 和 `millis()` 的区别。

---

### 第 2 周：ADC / PWM

**概念**

- ADC 分辨率（ESP32-S3 12 位）；
- ADC 衰减（attenuation）；
- PWM 占空比、频率；
- 模拟传感器换算。

**动手**

1. 电位器读 ADC；
2. PWM 调 LED 亮度；
3. 光敏/土壤传感器读值；
4. 串口画简单曲线（或 OLED 显示）。

**检查点**

- 能解释 0–4095 对应 0–3.3V；
- 能根据传感器手册换算物理量。

---

### 第 3 周：I2C / SPI / UART

**概念**

- I2C 地址、上拉、时钟；
- SPI 模式、CS；
- UART 波特率、TTL 电平。

**动手**

1. I2C 扫描；
2. SSD1306 OLED 显示；
3. BME280（I2C）或 DHT22（单总线）；
4. 串口 JSON 输出。

**检查点**

- 能独立接一个 I2C 传感器 + OLED；
- 能看懂模块的引脚定义。

---

### 第 4 周：项目 v1

**目标**：Smart Garden Node v1

- 读取：温度、湿度、土壤湿度、光照；
- 显示：OLED 轮流显示；
- 控制：按钮手动开关继电器；
- 串口：JSON 日志；
- 代码：非阻塞，无 `delay()`。

**交付物**

- 接线图；
- 代码仓库；
- 一段演示视频/截图；
- 一页笔记：遇到的问题和解决。

---

### 第 5 周：Wi-Fi / HTTP / NTP

**概念**

- STA 模式、DHCP；
- HTTP client；
- NTP 对时；
- JSON 解析（ArduinoJson）。

**动手**

1. Wi-Fi 扫描；
2. 连接路由器，打印 IP/RSSI；
3. NTP 获取时间；
4. HTTP GET 一个公开 API（天气/时间）。

**检查点**

- 断网/重连能自动恢复；
- 能解析 JSON 并打印字段。

---

### 第 6 周：MQTT + Home Assistant

**概念**

- Broker、Topic、QoS、Retain、LWT；
- MQTT 发布/订阅；
- HA MQTT 集成 / MQTT Discovery。

**动手**

1. 在 HA/PC 上跑 Mosquitto；
2. 发布 `garden/soil`、`garden/temp`；
3. 订阅 `garden/valve/set`；
4. HA 里创建实体/自动化；
5. 用 `mosquitto_sub` 观察消息。

**检查点**

- HA 能看到传感器数值；
- HA 能远程开关继电器；
- 理解 retain 和 LWT 的用途。

---

### 第 7 周：OTA / mDNS / NVS

**概念**

- Arduino OTA / ESP-IDF OTA；
- mDNS（`esp32.local`）；
- NVS（保存 Wi-Fi/阈值）。

**动手**

1. 加入 OTA；
2. 用 mDNS 访问；
3. 保存/读取配置；
4. 断网时用保存的配置重连。

**检查点**

- 不插 USB 能升级固件；
- 配置掉电不丢。

---

### 第 8 周：FreeRTOS 基础

**概念**

- Task、优先级、栈；
- Queue；
- 双核绑定（`xTaskCreatePinnedToCore`）；
- `loopTask` 是什么。

**动手**

1. 创建采集任务 + 打印任务；
2. 用 Queue 传数据；
3. 观察两个任务的调度。

**检查点**

- 能解释优先级/栈/队列；
- 能说出 `loop()` 跑在哪个任务里。

---

### 第 9 周：FreeRTOS 进阶

**概念**

- 信号量、互斥锁；
- 事件组；
- 看门狗；
- 任务间共享 I2C 的保护。

**动手**

1. 两个任务共享 I2C，用 mutex 保护；
2. 用事件组通知网络任务；
3. 加看门狗，模拟任务卡死。

**交付物**

- v3 多任务节点：采集、网络、控制分离，稳定运行 24 小时。

---

### 第 10 周：ESP-IDF 基础

**概念**

- 工程结构：`CMakeLists.txt`、`main/`、`components/`；
- `app_main()`；
- `menuconfig`、`sdkconfig`；
- FreeRTOS 已在运行。

**动手**

1. 新建 ESP-IDF 工程；
2. 点灯、读 GPIO；
3. 加一个自定义 component；
4. 用 `idf.py monitor` 看日志。

**检查点**

- 能独立创建/编译/烧录 ESP-IDF 工程；
- 能解释 `sdkconfig` 和 `menuconfig`。

---

### 第 11 周：ESP-IDF 进阶

**概念**

- Wi-Fi STA/AP；
- MQTT（`esp-mqtt`）；
- NVS；
- `esp_timer`；
- 事件循环。

**动手**

1. 用 ESP-IDF 重写 v2 节点；
2. Wi-Fi 连接 + MQTT 上报；
3. NVS 保存配置；
4. OTA。

**交付物**

- v4 ESP-IDF 节点，功能与 v2 对齐。

---

### 第 12 周：ESPHome + HA

**概念**

- ESPHome YAML；
- 组件：sensor、switch、binary_sensor、filter；
- 原生 API / MQTT；
- HA 自动化 + Dashboard。

**动手**

1. 用 ESPHome 重写节点；
2. HA 自动发现；
3. 复刻灌溉自动化（statistics + timer）；
4. 做 Dashboard；
5. 对比 v1–v5 的差异。

**交付物**

- v5 最终演示；
- 一页架构图 + 一页踩坑总结；
- 更新 `smart-hardware-2026.md` / `home-assistant-guide.md` 的笔记。

---

## 5. 硬件与配件清单

### 5.1 必备

| 物品 | 说明 |
|---|---|
| ESP32-S3-N16R8 开发板 | 已有 |
| USB-C 数据线 | 注意是**数据线**，不是纯充电线 |
| 5V/2A 电源 | 继电器/传感器多时用 |
| 面包板 + 杜邦线 | 公对公/公对母 |
| LED + 220Ω/330Ω 电阻 | 点灯 |
| 按钮 + 10kΩ 电阻 | 输入/消抖 |
| DHT22 或 BME280 | 温湿度；BME280 更稳（I2C） |
| 电容式土壤湿度传感器 | 模拟输出；比电阻式耐腐蚀 |
| 光敏电阻模块 / 光照传感器 | 模拟或 I2C |
| 3.3V 继电器模块（光耦隔离） | 控制灯/阀/风扇 |
| SSD1306 OLED（I2C） | 显示 |
| 万用表 | 测电压/通断 |

### 5.2 可选

| 物品 | 用途 |
|---|---|
| USB 逻辑分析仪（8 通道） | 调 I2C/SPI/UART，强烈推荐 |
| I2S MEMS 麦克风 | 语音/音频 |
| 摄像头 OV2640/OV5640 + FPC 转接 | 视觉；确认板子有 FPC 座 |
| SD 卡模块 | 数据记录 |
| 温湿度/气压/空气质量传感器 | 扩展 |
| 隔离电源/DC-DC | 继电器/电机 |

### 5.3 接线注意

- ESP32-S3 是 **3.3V 逻辑**，不要给 GPIO 灌 5V；
- 继电器线圈用独立 5V，共地；GPIO 只驱动光耦/三极管；
- 传感器电源 3.3V，确认模块支持；
- 大电流负载（灯/泵/电机）用继电器/驱动板，不要直接从板子取电。

---

## 6. 关键坑与避坑

| 坑 | 说明 | 解决 |
|---|---|---|
| PSRAM 没开 | N16R8 的 8MB PSRAM 用不了 | Arduino 选 **OPI PSRAM**；PlatformIO `qio_opi`；ESP-IDF Octal |
| Flash 选错 | 只用到 8MB/4MB | 选 16MB；分区方案匹配 |
| GPIO35/36/37 | Octal PSRAM 占用 | 不要当普通 GPIO |
| GPIO26–32 | Flash 占用 | 不要用 |
| GPIO19/20 | USB | 用原生 USB 时避开 |
| Strapping 引脚 | 0/3/45/46 上电电平 | 不要接会拉错电平的电路 |
| ADC2 + Wi-Fi | 可能受限 | 优先 ADC1（GPIO1–10） |
| 继电器不吸合 | 3.3V 驱动能力/电平 | 用光耦/三极管模块；独立 5V |
| 板子反复重启 | 供电不足/看门狗 | 好电源、加电容、查 brownout |
| 串口找不到 | 驱动/线/端口 | 装 CP2102/CH340 驱动；换数据线；选对 USB 口 |
| `delay()` 阻塞 | 多任务/网络卡顿 | 用 `millis()` / FreeRTOS |
| `String` 碎片 | 长时间运行内存碎片 | 用 `char[]` / `snprintf` |
| ESPHome 编译慢 | Pi 3B 编译重 | 在 PC 编译，OTA |
| 远程 Linux 烧录 | USB 不通 | 本地 Windows 烧录；或 WSL2 + usbipd |

---

## 7. 检查点与自测

每完成一个阶段，问自己：

1. 能否**不看教程**从零写出 Blink/按钮/LED？
2. 能否看懂开发板引脚图，避开 PSRAM/Flash/USB 引脚？
3. 能否用 `millis()` 写非阻塞代码？
4. 能否独立接 I2C 传感器 + OLED？
5. 能否把传感器数据发布到 MQTT，并在 HA 看到？
6. 能否用 retain/LWT 处理在线状态？
7. 能否做 OTA，不插 USB 升级？
8. 能否创建 FreeRTOS 任务，用队列传数据？
9. 能否用 mutex 保护共享 I2C？
10. 能否用 ESP-IDF 创建工程、menuconfig、编译烧录？
11. 能否用 ESPHome YAML 定义传感器/开关，并接 HA？
12. 能否写一个 HA 自动化，复刻你的灌溉逻辑？

> 任何一项做不到，就回到对应周重做项目；不要急着往下走。

---

## 8. 资源清单

### 官方文档

- [Arduino-ESP32 文档](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [ESP-IDF 文档（ESP32-S3）](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/)
- [ESP-IDF GitHub](https://github.com/espressif/esp-idf)
- [ESP32-S3 数据手册](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [ESP32-S3-WROOM-1 模组数据手册](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
- [ESPHome 文档](https://esphome.io/)
- [Home Assistant 文档](https://www.home-assistant.io/docs/)
- [FreeRTOS 文档](https://www.freertos.org/)
- [Zephyr 文档](https://docs.zephyrproject.org/)

### 教程与示例

- [Random Nerd Tutorials（ESP32/ESPHome/HA）](https://randomnerdtutorials.com/)
- [ESP-IDF 示例](https://github.com/espressif/esp-idf/tree/master/examples)
- [Arduino-ESP32 示例](https://github.com/espressif/arduino-esp32/tree/master/libraries)
- [ESP32-S3 CameraWebServer 示例](https://github.com/espressif/arduino-esp32/tree/master/libraries/ESP32/examples/Camera/CameraWebServer)
- [esp32-camera](https://github.com/espressif/esp32-camera)
- [ESP-DL](https://github.com/espressif/esp-dl)
- [ESP-WHO](https://github.com/espressif/esp-who)
- [Edge Impulse ESP32-S3](https://docs.edgeimpulse.com/docs/boards/espressif-esp32-s3)
- [ESPHome Native API](https://esphome.io/components/api/)
- [ESPHome MQTT](https://esphome.io/components/mqtt/)

### 本仓库相关文档

- [smart-hardware-2026.md](smart-hardware-2026.md)：平台地图与概念
- [home-assistant-guide.md](home-assistant-guide.md)：HA 入门与实战
- [resource/autoVegetable/ARCHITECTURE.md](resource/autoVegetable/ARCHITECTURE.md)：旧项目架构

---

## 9. 时间预算与调整

| 目标 | 时间 | 侧重 |
|---|---|---|
| HA / ESPHome 快速上手 | 6–8 周 | 第 1–7 周 + 第 12 周 |
| 扎实嵌入式基础 | 12 周 | 全部核心 |
| 加摄像头 / TinyML | 16–20 周 | 核心 + 第 13–16 周 |
| 加 Zephyr | 20–24 周 | 核心 + 第 17–20 周 |
| 产品化 | 持续 | PCB/电源/EMC/安全 |

如果时间少：

- 每周至少 **一次动手 + 一次复盘**；
- 宁可少做，不要只看不练；
- 每个阶段留一个可演示的版本。

---

## 10. 第一周每日清单（拿到板子就能做）

| 天 | 任务 | 产出 |
|---|---|---|
| Day 1 | 装 Arduino IDE + ESP32 core；Blink | 板子亮灯 |
| Day 2 | 串口日志；板子信息；Wi-Fi 扫描 | 串口能看到网络列表 |
| Day 3 | 按钮 + LED；millis 非阻塞 | 按钮控制、两个不同频率闪灯 |
| Day 4 | I2C 扫描；OLED 显示 | OLED 显示文字 |
| Day 5 | DHT22 / BME280 | 串口/OLED 显示温湿度 |
| Day 6 | 继电器模块 | 按钮/串口控制继电器 |
| Day 7 | 复盘 + 笔记 + Git | 一页接线/踩坑笔记 |

---

## 11. 最后：这份计划怎么用

- 不要把它当“必须按天完成”的课表；按周推进即可；
- 每完成一周，更新一次笔记和 Git；
- 每完成一个版本（v1–v5），做一次演示；
- 遇到问题，先查官方文档/示例，再查社区；
- 如果某个方向特别感兴趣（HA / RTOS / AI / Zephyr），就多花时间，不必平均用力。

> 你已经有 Arduino、汽车仪表、autoVegetable 的经验，缺的不是“从零开始”，而是**把旧经验接到新平台**。这块 N16R8 足够你从点灯一路玩到 ESP-IDF、ESPHome、HA、摄像头和 TinyML。

---

## 附录：N16R8 快速配置卡

### Arduino IDE

```text
Board: ESP32S3 Dev Module
Flash Size: 16MB (128Mb)
PSRAM: OPI PSRAM
USB CDC On Boot: Enabled
CPU Frequency: 240MHz
Flash Mode: QIO 80MHz
Upload Speed: 921600
```

### PlatformIO

```ini
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
board_build.flash_size = 16MB
board_build.arduino.memory_type = qio_opi
board_build.partitions = default_16MB.csv
build_flags = -DBOARD_HAS_PSRAM
monitor_speed = 115200
```

### ESP-IDF

```bash
idf.py set-target esp32s3
idf.py menuconfig   # Flash 16MB, PSRAM Octal
idf.py build
idf.py -p COMx flash monitor
```

### ESPHome

```yaml
esp32:
  board: esp32-s3-devkitc-1
  framework:
    type: esp-idf
  flash_size: 16MB

psram:
  mode: octal
  speed: 80MHz
```
