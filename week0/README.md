# Week 0 详细指南：环境搭建与面包板测试电路

> 对应 [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md) 第 2 节「环境搭建」
> 目标：把开发环境、面包板电路、串口、I2C、Wi-Fi、Git 全部跑通，为第 1 周打好地基

| 项目     | 内容                                                       |
| -------- | ---------------------------------------------------------- |
| 更新日期 | 2026-12-10                                                 |
| 硬件     | ESP32-S3-N16R8（16MB Flash / 8MB PSRAM）                   |
| 前置     | 无；只需要一块板、一根 USB **数据线**                |
| 时长     | 1–3 天，每天 1–2 小时                                    |
| 代码位置 | 本目录下的 `w0_*` 子文件夹（文件夹名必须 = .ino 文件名） |
| 用法     | 按顺序做；每节的验收通过后再进下一节                       |

---

## 1. 本章验收总览

| 验收项                               | 对应章节  | 状态 |
| ------------------------------------ | --------- | ---- |
| 能编译并烧录 Blink                   | 第 6 节   | [ ]  |
| 串口能看到日志                       | 第 9.1 节 | [ ]  |
| 能扫描 Wi-Fi                         | 第 9.2 节 | [ ]  |
| 能运行 I2C 扫描，看到 OLED 地址 0x3C | 第 8 节   | [ ]  |
| 知道板子哪些引脚可用/不可用          | 第 4 节   | [ ]  |
| 代码已放进 Git                       | 第 10 节  | [ ]  |

---

## 2. 准备清单

| 物品                         | 说明                                    |
| ---------------------------- | --------------------------------------- |
| ESP32-S3-N16R8 开发板        | 已有                                    |
| USB-C **数据线**       | 不是纯充电线（新手第一大坑）            |
| 面包板 + 杜邦线              | 公对公；红/黑/黄分开用                  |
| LED + 330Ω 电阻             | 电路 1                                  |
| 轻触按钮（4 脚）             | 可选，第 1 周预热                       |
| SSD1306 OLED（I2C，128×64） | 电路 3；没到货可先用任意 I2C 模块或跳过 |
| 万用表                       | 验证面包板电源轨通断、量电压            |

> 本周**不要**接继电器、5V 传感器模块、电机等大电流负载。整个 Week 0 只用 USB 供电。

---

## 3. 安装 Arduino IDE 与 ESP32 核心

### 3.1 安装步骤

1. 安装 **Arduino IDE 2.x**（arduino.cc 官网）。
2. `File → Preferences → Additional boards manager URLs` 填入：
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
   （如果 Boards Manager 里直接能搜到 esp32 就跳过这步）
3. `Boards Manager` 搜索 **esp32 by Espressif Systems**，安装最新稳定版（3.x）。
4. 开发板选择 **ESP32S3 Dev Module**，按下表设置。

### 3.2 关键设置（N16R8）

| 设置项               | 值                           | 说明                                               |
| -------------------- | ---------------------------- | -------------------------------------------------- |
| Board                | ESP32S3 Dev Module           |                                                    |
| **Flash Size** | **16MB (128Mb)**       | N16 = 16MB                                         |
| **PSRAM**      | **OPI PSRAM**          | R8 = 8MB Octal PSRAM，**选错就用不了 PSRAM** |
| Partition Scheme     | Huge APP (3MB No OTA) 先跑通 | 第 7 周做 OTA 前换 16MB + OTA 方案                 |
| CPU Frequency        | 240MHz                       |                                                    |
| Flash Mode           | QIO 80MHz                    |                                                    |
| Upload Speed         | 921600（失败改 460800）      |                                                    |
| USB CDC On Boot      | 见 3.4 节表格                |                                                    |
| Port                 | 选带 `(ESP32-S3)` 的串口   |                                                    |

### 3.3 Boards Manager 里两个 ESP32 包的区别（重要）

Boards Manager 里会出现两个包，**只装 Espressif 那个**：

|            | **Arduino ESP32 Boards**（by Arduino）  | **esp32**（by Espressif Systems）            |
| ---------- | --------------------------------------------- | -------------------------------------------------- |
| 维护者     | Arduino 公司                                  | Espressif（乐鑫，芯片原厂）                        |
| 本质       | 从乐鑫核心派生的、为 Arduino 自家板定制的核心 | 官方通用 Arduino-ESP32 核心                        |
| 支持板子   | 主要是 **Arduino Nano ESP32**           | 全系列：ESP32 / S2 / S3 / C3 / C6 / C5 / H2 / P4… |
| 板子列表   | `Arduino Nano ESP32` 等寥寥几项             | `ESP32S3 Dev Module` 等几百项                    |
| 更新节奏   | 通常滞后于乐鑫核心                            | 最新特性最先到这里                                 |
| 你的 N16R8 | ❌ 不适用（没有 ESP32S3 Dev Module 选项）     | ✅ 就是它                                          |

记忆法：**芯片原厂的包 = 通用；板子厂商的包 = 只服务自家板。** 如果误装了 Arduino 那个包，可以在 Boards Manager 里 Remove 掉，不影响其他设置。

### 3.4 两个 USB 口怎么选

很多 N16R8 板子有两个 Type-C：一个标 `COM/UART`（板载 CH343/CP2102 桥接芯片），一个标 `USB`（芯片原生 USB）。

| 你插的口                | USB CDC On Boot    | Serial 输出到哪    |
| ----------------------- | ------------------ | ------------------ |
| `COM/UART` 口（桥接） | **Disabled** | 该 COM 口（UART0） |
| `USB` 口（原生）      | **Enabled**  | 原生 USB 串口      |

**首次烧录建议用 `COM/UART` 口**，最稳。

- 设备管理器里看不到端口 → 装 CH343 或 CP210x 驱动。
- 驱动正常仍连不上 → 按住 **BOOT**，点一下 **RESET/EN**，松开 BOOT，进入下载模式再点上传。

---

## 4. 引脚地图：哪些能用，哪些别碰

| 区域                        | 用途                              | 结论                                                                     |
| --------------------------- | --------------------------------- | ------------------------------------------------------------------------ |
| GPIO26–32                  | SPI Flash                         | ❌ 禁用                                                                  |
| GPIO33–37                  | Octal PSRAM（N16R8 重点）         | ❌ 一律别用（文档只列 35–37，稳妥起见 33–37 都避开，以板子原理图为准） |
| GPIO19 / 20                 | USB D- / D+                       | ❌ 用原生 USB 时别占用                                                   |
| GPIO43 / 44                 | UART0 TX/RX（接桥接芯片）         | ❌ 别当普通 IO                                                           |
| GPIO0 / 3 / 45 / 46         | Strapping（上电电平决定启动模式） | ⚠️ 别接会被拉低/拉高的电路                                             |
| GPIO11–20（ADC2）          | 模拟输入                          | ⚠️ Wi-Fi 开启时不可靠；模拟量优先 **ADC1（GPIO1–10）**          |
| **GPIO4 / 5 / 8 / 9** | **本周选用**                | ✅ 安全、都在 ADC1 区、远离 Strapping                                    |

本周固定引脚：**LED = GPIO4，按钮 = GPIO5，I2C SDA = GPIO8，SCL = GPIO9。**

---

## 5. 面包板五分钟入门

```text
 + 轨（红）──────────────────────────   ← 通常整条连通（用万用表通断档确认）
 − 轨（蓝）──────────────────────────
 a b c d e │ a b c d e │ a b c d e
 └─同列 5 孔互相连通─┘   列与列之间不通
 ────────── 中间凹槽 ──────────
 f g h i j │ f g h i j │ f g h i j
 − 轨（蓝）──────────────────────────
 + 轨（红）──────────────────────────
```

三条规则：

1. **同一列（a–e 或 f–j）的 5 个孔是同一个网络**；相邻列不相通。元件"跨列"插，就是用元件把两列连起来。
2. 两侧红/蓝电源轨一般整条连通，但有的面包板中间断开——**第一次用先量一下通断**。
3. 习惯：**拔掉 USB 再改线**；红 = 3V3、黑 = GND、黄/绿 = 信号；插拔垂直用力，别斜着掰。

---

## 6. 电路 1：LED（对应验收 1）

电路：

```text
GPIO4 ──[330Ω]──▶|── GND
                 LED（长脚进电阻侧，短脚进 GND 侧）
```

330Ω 限流约 4mA，任何颜色都安全（红色 Vf≈2V：(3.3−2)/330 ≈ 4mA）。LED 长脚 = 阳极(+)，短脚 = 阴极(−)；电阻无极性，放阳极或阴极侧都行。

面包板接线（列号可平移，原理不变）：

| 步骤 | 插法                                                                               |
| ---- | ---------------------------------------------------------------------------------- |
| 1    | 黄线：板子 **GPIO4** → 面包板 **1a**                                  |
| 2    | 电阻一脚 **1b**（与 1a 同列 = 连通），另一脚跨到 **4a**（跨 3 个列孔） |
| 3    | LED 长脚 **4b**（与 4a 同列），短脚自然落在 **5b**                     |
| 4    | 黑线：**5a**（与 5b 同列）→ **− 电源轨**                             |
| 5    | 板子 **GND** → − 电源轨                                                    |
| 6    | 板子 **3V3** → + 电源轨（本电路不用，但养成接好的习惯）                     |

代码 → `w0_blink/w0_blink.ino`：

```cpp
// w0_blink.ino — 第 0 周：外接 LED 闪烁
const int LED_PIN = 4;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("blink start");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(500);
  digitalWrite(LED_PIN, LOW);
  delay(500);
}
```

**验收**：LED 以 1 秒周期闪烁；串口出现 `blink start`。

> 为什么不用 `LED_BUILTIN`：不少 S3 开发板的板载"灯"是接在 GPIO48 的 **WS2812 可寻址 RGB 灯**，`digitalWrite` 点不亮；有的板子干脆没有用户灯。用面包板外接 LED 最可控。

---

## 7. 电路 2：按钮切 LED（可选，第 1 周预热）

```text
GPIO5 ──┬── 按钮 ── GND
        │
   INPUT_PULLUP（芯片内部上拉，不用外接电阻）
```

4 脚轻触按钮：**同侧两脚内部常通**，按下时两组导通。最保险的接法是用**对角两只脚**：一脚接 GPIO5，对角另一脚接 GND。按钮跨在中间凹槽上，四脚落两列（如 10b/10f/12b/12f），GPIO5 接 **10b**，GND 接 **12f**。未按下读到 HIGH，按下读到 LOW。

代码 → `w0_button_led/w0_button_led.ino`：

```cpp
// w0_button_led.ino — 按钮切换 LED，带消抖，不使用 delay()
const int LED_PIN = 4;
const int BTN_PIN = 5;
const unsigned long DEBOUNCE_MS = 30;

bool ledState = false;
int lastReading = HIGH;   // 内部上拉：未按下 = HIGH
int stableState = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);   // 按钮另一端接 GND
  digitalWrite(LED_PIN, LOW);
  Serial.begin(115200);
  Serial.println("button test start");
}

void loop() {
  int reading = digitalRead(BTN_PIN);

  if (reading != lastReading) {          // 电平抖动，重新计时
    lastChangeMs = millis();
    lastReading = reading;
  }

  if (millis() - lastChangeMs > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;               // 稳定超过 30ms，认定为有效变化
    if (stableState == LOW) {            // 按下
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      Serial.printf("pressed: LED %s\n", ledState ? "ON" : "OFF");
    }
  }
}
```

**验收**：按一次切换一次，串口打印变化；连续快速按动不会乱跳（消抖有效）。

---

## 8. 电路 3：I2C OLED（对应验收 4）

接线只有 4 根：

| OLED 引脚 | 板子  |
| --------- | ----- |
| VCC       | 3V3   |
| GND       | GND   |
| SDA       | GPIO8 |
| SCL       | GPIO9 |

注意：

1. 模块丝印有时和实际引脚顺序不一致，先看模块背面标注；
2. 多数模块自带 4.7kΩ 上拉，**不要再外加**；有的模块反而没有，扫不到时再补；
3. 模块要 3.3V 版（或自带稳压的 5V 兼容版）。

先跑扫描 → `w0_i2c_scan/w0_i2c_scan.ino`：

```cpp
// w0_i2c_scan.ino — 扫描 I2C 总线，SSD1306 常见地址 0x3C（少数 0x3D）
#include <Wire.h>

const int I2C_SDA = 8;
const int I2C_SCL = 9;

void setup() {
  Serial.begin(115200);
  delay(1500);                       // 等 USB CDC 枚举
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);             // 先 100kHz 求稳

  Serial.printf("I2C scan (SDA=%d, SCL=%d)...\n", I2C_SDA, I2C_SCL);
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("found device at 0x%02X\n", addr);
      found++;
    }
  }
  if (found == 0) {
    Serial.println("no device found. 依次检查：");
    Serial.println("1) VCC/GND 是否接对，模块是否 3.3V");
    Serial.println("2) SDA/SCL 是否接反");
    Serial.println("3) 模块是否有上拉电阻（没有则外接 4.7k 到 3V3）");
  } else {
    Serial.printf("total %d device(s)\n", found);
  }
}

void loop() {}
```

看到 `0x3C` 说明接线和总线都通了。然后装 **U8g2** 库（Library Manager 搜 `U8g2`，作者 Oliver），跑 `w0_oled_hello/w0_oled_hello.ino`：

```cpp
// w0_oled_hello.ino — SSD1306 128x64 显示三行字
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// 参数顺序：rotation, reset, clock(SCL), data(SDA)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
    U8G2_R0, U8X8_PIN_NONE, /* clock=SCL */ 9, /* data=SDA */ 8);

void setup() {
  Serial.begin(115200);
  u8g2.begin();

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB14_tr);
  u8g2.drawStr(0, 20, "Hello Week 0");
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(0, 40, "ESP32-S3-N16R8");
  u8g2.drawStr(0, 54, "SSD1306 128x64 I2C");
  u8g2.sendBuffer();

  Serial.println("OLED updated");
}

void loop() {}
```

> 如果屏是 128×32，把构造函数里的 `128X64` 换成 `128X32`。黑屏但 I2C 扫描正常，八成是型号或初始化顺序问题。

**验收**：I2C 扫描输出 `0x3C`；OLED 亮起三行字。

---

## 9. 不用接线的两个测试

### 9.1 板子信息（对应验收 2，验证 Flash / PSRAM）

代码 → `w0_board_info/w0_board_info.ino`：

```cpp
// w0_board_info.ino — 验证 N16R8：Flash 16MB、PSRAM 8MB
void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("===== ESP32-S3 board info =====");
  Serial.printf("Chip model   : %s\n", ESP.getChipModel());
  Serial.printf("Chip revision: %d\n", ESP.getChipRevision());
  Serial.printf("CPU frequency: %lu MHz\n", (unsigned long)ESP.getCpuFreqMHz());
  Serial.printf("Flash size   : %lu bytes (%.0f MB)\n",
                (unsigned long)ESP.getFlashChipSize(),
                ESP.getFlashChipSize() / 1048576.0);
  Serial.printf("PSRAM size   : %lu bytes (%.0f MB)\n",
                (unsigned long)ESP.getPsramSize(),
                ESP.getPsramSize() / 1048576.0);
  Serial.printf("Free heap    : %lu bytes\n", (unsigned long)ESP.getFreeHeap());
  Serial.printf("SDK version  : %s\n", ESP.getSdkVersion());
  Serial.printf("MAC (efuse)  : %012llX\n", ESP.getEfuseMac());
  Serial.println("期望：Flash=16777216，PSRAM=8388608；PSRAM=0 说明 OPI PSRAM 选错了");
}

void loop() {
  delay(5000);
  Serial.printf("free heap: %lu bytes\n", (unsigned long)ESP.getFreeHeap());
}
```

**验收**：串口打印 `PSRAM size : 8388608 bytes (8 MB)`；若为 0，回到 3.2 节改设置。

### 9.2 Wi-Fi 扫描（对应验收 3）

代码 → `w0_wifi_scan/w0_wifi_scan.ino`：

```cpp
// w0_wifi_scan.ino — 验证射频正常，不需要接任何电路
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1500);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("scanning Wi-Fi (2-5s)...");
  int n = WiFi.scanNetworks();            // 同步扫描，会阻塞
  Serial.printf("found %d networks:\n", n);
  Serial.println("No.  SSID                              RSSI  CH  SEC");
  for (int i = 0; i < n; i++) {
    Serial.printf("%2d   %-32s  %4d  %3d  %s\n",
                  i + 1,
                  WiFi.SSID(i).c_str(),
                  WiFi.RSSI(i),
                  WiFi.channel(i),
                  (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "open" : "enc");
  }
  WiFi.scanDelete();
}

void loop() {}
```

**验收**：串口列出周围 Wi-Fi 的 SSID、RSSI、信道。

---

## 10. Git（对应验收 6）

### 10.1 把 ARCHITECTURE.md 提交进旧项目仓库

```bash
cd "D:/zhy/ESP32学习/resource/autoVegetable"
git add ARCHITECTURE.md
git commit -m "Add architecture notes"
```

### 10.2 给学习工作区建仓库

`resource/autoVegetable` 自带 Git 仓库，顶层用 `.gitignore` 排除它，避免嵌套仓库问题：

```bash
cd "D:/zhy/ESP32学习"
git init
printf 'resource/\n' > .gitignore
git add .
git commit -m "Initial commit: learning docs"
```

### 10.3 目录结构

```text
ESP32学习/
├── week0/
│   ├── README.md          # 本文档
│   ├── w0_blink/          # 待添加
│   ├── w0_board_info/     # 待添加
│   ├── w0_wifi_scan/      # 待添加
│   ├── w0_i2c_scan/       # 待添加
│   ├── w0_oled_hello/     # 待添加
│   └── w0_button_led/     # 可选，待添加
├── resource/              # 被 .gitignore 排除
└── *.md                   # 三份学习笔记 + CLAUDE.md
```

> Arduino 要求 **文件夹名 = .ino 文件名**（如 `w0_blink/w0_blink.ino`），否则 IDE 打不开。
> 本文档中的代码是初始参考版本；以 `w0_*` 文件夹里的 sketch 为准。

---

## 11. 三天安排建议

| 天    | 任务                                         | 验收                       |
| ----- | -------------------------------------------- | -------------------------- |
| Day 1 | 装 IDE + core；烧 Blink；跑板信息            | 串口看到 `PSRAM=8388608` |
| Day 2 | 面包板 LED + 按钮；跑 Wi-Fi 扫描             | 按钮可靠切换 LED，不抖     |
| Day 3 | 接 OLED；I2C 扫描 + Hello；写笔记 + Git 提交 | `0x3C` 出现，屏幕亮字    |

---

## 12. 故障排查速查

| 现象                         | 最可能原因                       | 处理                                         |
| ---------------------------- | -------------------------------- | -------------------------------------------- |
| 设备管理器没有端口           | 充电线 / 驱动缺失                | 换数据线；装 CH343 / CP210x 驱动             |
| 上传失败 "Failed to connect" | 没进下载模式 / 端口错 / 速率高   | 按住 BOOT→点 RESET→松 BOOT 再传；降 460800 |
| 上传成功但串口无输出         | USB CDC 设置与所用口不匹配       | 对照 3.4 节表格改设置，按一下 EN 复位        |
| 串口乱码                     | 波特率不对                       | 监视器选 115200                              |
| 板子反复重启（boot loop）    | 供电不足 / PSRAM 选项错误        | 换 USB 口或线；确认 16MB + OPI PSRAM         |
| PSRAM 打印 0                 | OPI PSRAM 没选 / 板子不是 R8     | 改设置；核对板子丝印                         |
| I2C 扫不到设备               | 接线、上拉、模块电压             | 按扫描代码提示检查；换 0x3D 试               |
| LED 不亮                     | 极性反 / 电阻没跨对列 / 引脚写错 | 长脚朝 GPIO 侧；用万用表确认列的连通         |
| 选了板子却编译报错缺板型     | 装成了 Arduino ESP32 Boards 包   | 回到 3.3 节，改装 Espressif 的包             |

---

## 13. 验收清单（打勾）

| 检查项                  | 完成 |
| ----------------------- | ---- |
| 编译并烧录 Blink        | [ ]  |
| 串口能看到日志          | [ ]  |
| 能扫描 Wi-Fi            | [ ]  |
| I2C 扫描看到 0x3C       | [ ]  |
| 知道哪些引脚可用/不可用 | [ ]  |
| 代码已放进 Git          | [ ]  |

> 任何一项没通过，就留在本周修好，不要急着进第 1 周。

---

## 14. 本周笔记模板（建议复制到项目日志）

```markdown
# Week 0 项目日志

## 硬件
- 板子型号 / 丝印：
- 用的 USB 口（COM/原生）：
- 驱动的芯片（CH343/CP210x/无）：

## 接线
- LED：GPIO? → 电阻 ?Ω → GND
- 按钮：GPIO? → GND（内部上拉）
- OLED：SDA=GPIO?，SCL=GPIO?，地址 0x??

## 踩过的坑
1. 现象 → 原因 → 解决

## 关键数据
- Flash / PSRAM 实测：
- 编译时间 / 上传速率：
```

---

## 15. 第 1 周预告

第 1 周进入 Arduino 基础：GPIO、按钮消抖、`millis()` 非阻塞、串口调试。本周电路 2 的按钮代码就是预演——到第 1 周你会把它拆开重写，并加上"两个不同频率的闪灯"练习。
