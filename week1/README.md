# Week 1 详细指南：Arduino 基础（GPIO / 按钮 / millis / 串口）

> 对应 [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md) 第 1 周（§3 表格第 1 行 + §4「第 1 周：Arduino 基础」）
> 目标：把 Week 0 里"照着能跑"的按钮、LED、millis 代码，变成**离开教程能独立写出来、并且讲得清原理**

| 项目 | 内容 |
|---|---|
| 更新日期 | 2026-12-15 |
| 硬件 | ESP32-S3-N16R8（16MB Flash / 8MB PSRAM）+ 面包板 LED + 按钮 |
| 前置 | [week0/README.md](../week0/README.md) 全部验收通过 |
| 计划出处 | §3 第 1 行、§4 第 1 周、§7 自测第 1、3 条 |
| 时长 | 5–8 小时（建议 4 次：1.5 + 1.5 + 1.5~2 + 1） |
| 代码位置 | 本目录下的 `w1_*` 子文件夹（文件夹名 = .ino 文件名） |
| 用法 | 按 T1 → T2 → T3 → T4 顺序做；每节验收通过再看附录的参考实现 |

---

## 1. 本周验收总览

| 验收项 | 对应任务 | 状态 |
|---|---|---|
| 不看教程从零写出"按钮控制 LED"（消抖、非阻塞、串口打印） | T1 | [ ] |
| 能解释 INPUT / INPUT_PULLUP / 悬空输入 | T2、第 4.1 节 | [ ] |
| 能解释 delay() 和 millis() 的区别 | 第 4.2 节、自测 2 | [ ] |
| 用 millis() 实现两个不同频率的闪灯，互不阻塞 | T3 | [ ] |
| 串口正确打印 pressed / released / long press | T4 | [ ] |
| 代码与笔记提交 Git | 第 10 节 | [ ] |

---

## 2. 本周的定位：不是重学，是"离开教程"

Week 0 你已经完成：LED 闪烁、板载 RGB、按钮 + 消抖 + millis、串口打印、I2C 扫描、OLED、Wi-Fi 扫描。

对照计划文档第 1 周的"动手"，本周做了去重和升级：

| 计划文档的"动手" | 本周处理 |
|---|---|
| 1. Blink | 已在 week0 做过 → 并入 T1（独立重写） |
| 2. 按钮控制 LED | week0 做过 → T1 要求**不看旧代码**重写 |
| 3. millis 两个不同频率闪灯 | 新内容 → T3 |
| 4. 串口打印按钮状态 | 有基础 → T4 升级为事件（pressed / released / long press） |

**本周的验收标准不是"能跑"，而是"不抄"。**
能把上周的代码关掉、从空白 sketch 重新写对，并且把每行为什么这么写讲清楚，才算过关。

---

## 3. 硬件与接线

沿用 week0 的电路，不需要买新东西：

| 器件 | 接线 | 用途 |
|---|---|---|
| 外接 LED + 330Ω | GPIO4 → 330Ω → LED 长脚；短脚 → GND | 快灯 / T1 的 LED |
| 按钮（4 脚） | GPIO5 → 一脚；**对角**另一脚 → GND | 输入（INPUT_PULLUP） |
| 板载 WS2812 RGB | GPIO48，无需接线，`neopixelWrite()` 控制 | 慢灯（T3） |
| 第二个外接 LED + 330Ω（可选） | GPIO6 → 330Ω → LED → GND | 不想用 RGB 时的慢灯 |
| SSD1306 OLED（可选） | 沿用 week0：SDA=GPIO8、SCL=GPIO9、0x3C | 可选扩展 |

```text
GPIO4 ──[330Ω]──▶|── GND        （外接 LED，长脚朝 GPIO 侧）
GPIO5 ──┬── 按钮 ── GND         （INPUT_PULLUP：未按=1，按下=0）
GPIO48（板载 RGB，WS2812：neopixelWrite(48, 0, 64, 0) = 绿）
GPIO6 ──[330Ω]──▶|── GND        （可选：第二个外接 LED）
```

安全提醒（同 week0）：3.3V 逻辑，不要给 GPIO 灌 5V；**断电改线**；避开 GPIO26–32（Flash）、GPIO33–37（Octal PSRAM）、GPIO19/20（USB）、GPIO0/3/45/46（Strapping）。

---

## 4. 核心概念（先读再动手）

### 4.1 GPIO 的常用模式

| 模式 | 含义 | 典型用途 |
|---|---|---|
| `OUTPUT` | 引脚主动输出高/低电平 | 驱动 LED、继电器 |
| `INPUT` | 只读外部电平；没有外部电路确定电平时会**悬空（floating）** | 外部已有上拉/下拉电阻时 |
| `INPUT_PULLUP` | 输入 + 内部上拉（ESP32-S3 约 45kΩ 量级），未接时读到 HIGH | 按钮接 GND（**低电平有效**） |
| `INPUT_PULLDOWN` | 输入 + 内部下拉，未接时读到 LOW | 按钮接 3V3（高电平有效） |

- **悬空为什么危险**：输入引脚阻抗极高，像一根小天线，会拾取环境噪声 → 读数随机跳变。
- **低电平有效（active-low）**：按钮一端接引脚、一端接 GND；平时被内部上拉拉高 = 1，按下接地 = 0。
- 内部上拉阻值较大（约 45kΩ），日常够用；要求更高可外接 10kΩ 上拉。

### 4.2 delay() vs millis()

| | `delay(500)` | `millis()` 计时 |
|---|---|---|
| 程序 | 停住 500ms，什么都不干 | 继续跑，每次路过看一眼表 |
| 按钮能响应吗 | 不能（等完才读到） | 能 |
| 适合 | 初始化阶段、单任务简单演示 | 多任务、交互、网络 |

**三行套路**（要能默写）：

```cpp
if (millis() - lastTime >= interval) {
  lastTime = millis();     // 到点了，记录本次时刻
  // 到点要做的事
}
```

**溢出安全**：`millis()` 是 32 位无符号数，约 **49.7 天**回绕到 0。用**减法** `millis() - lastTime` 时，回绕后结果依然正确；不要写 `millis() >= lastTime + interval`（回绕后会卡住）。时间戳变量类型一律 `unsigned long`，**不能用 `int`**。

补充：`micros()` 同理但单位是微秒（32 位约 71.6 分钟回绕），本周用不到。

### 4.3 消抖：为什么 + 多久

- 机械按钮按下/松开的瞬间，金属触点会弹跳 **1–10ms**，电平在 0/1 之间来回抖动多次 → 一次按键被误判成好几次。
- 常用做法：**连续稳定 N 毫秒才承认**（N 一般 20–50ms，本周取 30ms）。
- 实现要点（week0 写过，本周要能独立写出来并解释每一行）：
  - `reading` 和 `lastReading` 不同 → 说明有变化 → `lastChangeMs = millis()` 重新计时；
  - 只有 `millis() - lastChangeMs > DEBOUNCE_MS` **且** `reading != stableState` 才更新 `stableState`，此时才产生"一次有效事件"。

### 4.4 串口调试原则

- `Serial.begin(115200)`，监视器波特率一致；用 USB CDC 时 `delay(1000)` 等枚举。
- **只在事件发生时打印**（状态变化、错误），不要每圈 `loop` 都打——每秒几万行会刷屏、拖慢程序。
- 格式符：`%d` int、`%lu` unsigned long、`%s` 字符串、`%02X` 十六进制。
- 想持续观察变量时，用 `millis()` 定时每 500ms 打一次。

---

## 5. T1：不看教程重写"按钮控制 LED"（核心交付物）

**规则**：不准打开 `week0/w0_button_rgb` 和 `week0/w0_rgb_blink` 里的代码；从空白 sketch 写；写完后再对比。

**需求**：

1. 外接 LED 在 GPIO4；按钮在 GPIO5（一脚接 GND，INPUT_PULLUP）；
2. 每按一次按钮，LED 亮/灭切换一次；
3. 消抖：30ms 稳定窗口，用 `millis()`，**不用 `delay()`**；
4. 串口每次状态变化打印一行，例如 `pressed: LED ON` / `pressed: LED OFF` / `released`；
5. 全程没有 `delay()`。

**提示**：

- 需要 4 个状态变量：`lastReading`、`stableState`、`lastChangeMs`、`ledState`；
- 分清两层：**原始电平变化**（进 debounce 计时）和**确认后的状态**（`stableState` 改变才是事件）；
- 按钮低电平有效：`stableState == LOW` 才是按下。

**验收**：

- 一次写对（最多查 API 签名，不抄逻辑）；
- 快速连按不乱跳；
- 串口输出与 LED 实际状态一致。

**建议路径**：`week1/w1_button_led/w1_button_led.ino`。

---

## 6. T2：上拉/下拉实验（理解 GPIO 输入）

**实验步骤**：

1. 在 T1 代码上把 `pinMode(BTN_PIN, INPUT_PULLUP)` 临时改成 `pinMode(BTN_PIN, INPUT)`；
2. 加一段每 100ms 打印一次的 `Serial.printf("raw=%d\n", digitalRead(BTN_PIN))`；
3. 不按按钮，观察串口——读数会随机在 0/1 之间乱跳（**悬空 floating**，手靠近、线碰一下都会变）；
4. 改回 `INPUT_PULLUP` → 稳定为 1；按下 → 0。

**记录到笔记**：现象 + 解释（输入阻抗高、没有确定电平、上拉给出确定的高电平）。

**要能回答**：

- 为什么悬空会乱跳？
- 为什么 `INPUT_PULLUP` 时未按 = 1、按下 = 0？
- 想让"按下 = 1"该用什么模式？（按钮接 3V3 + `INPUT_PULLDOWN`，或外接下拉电阻）

---

## 7. T3：两个不同频率的闪灯（millis 核心任务）

**需求**：

- 两个输出各按自己的节奏闪烁，同时**按钮随时可响应**：
  - **快灯**：外接 LED（GPIO4），每 100ms 翻转一次（约 5Hz 方波）；
  - **慢灯**：板载 RGB（GPIO48，`neopixelWrite(RGB_PIN, 0, 64, 0)` 绿 / `neopixelWrite(RGB_PIN, 0, 0, 0)` 灭），每 700ms 切换一次；或第二个外接 LED（GPIO6，每 700ms 翻转）；
  - **按钮**（GPIO5）：按下时翻转一个"启停开关"，让快灯暂停/继续，并在串口打印状态；
- 两个灯各有自己的 `lastTime` 变量；按钮消抖用 T1 的代码；
- 全程无 `delay()`。

**验收**：肉眼能区分两种节奏；任意时刻按按钮立即响应。

**关键思考题**（写进笔记）：

- 如果把快灯改成 `digitalWrite(4,HIGH); delay(100); digitalWrite(4,LOW); delay(100);`，慢灯和按钮会被卡成什么样？
- 为什么两个 `lastTime` 必须分开？（共用一个变量会互相"重置进度"）

**进阶（可选）**：把闪烁任务抽象成数组：

```cpp
struct BlinkTask {
  int pin;
  unsigned long interval;
  unsigned long last;
  bool state;
};
```

为第 8–9 周的 RTOS 多任务提前建立直觉。

**建议路径**：`week1/w1_dual_blink/w1_dual_blink.ino`。

---

## 8. T4：按钮事件 + 串口调试（按下 / 松开 / 长按）

**需求**：

1. 串口打印三种事件：`pressed`、`released`、`long press`（按住 ≥ 1000ms 时打一次）；
2. 长按检测不能阻塞（不能用 `delay()` 等 1 秒）；
3. 只在事件发生时打印，不刷屏。

**提示**：

- 按下时记下 `pressStartMs = millis()`；
- 在 `loop` 里：如果当前是按下状态、尚未触发过长按、且 `millis() - pressStartMs >= 1000` → 打印 `long press` 并置标志；
- 松手时清零标志；
- 需要 `bool longPressFired` 防止按住不放时重复打印。

**验收**：串口输出与手动操作完全对应；按住 1 秒只打印一次 long press；松手打印 released。

**建议路径**：`week1/w1_button_events/w1_button_events.ino`。

---

## 9. 目录结构

```text
week1/
├── README.md            # 本文档
├── w1_button_led/       # T1 核心交付物
├── w1_dual_blink/       # T3
└── w1_button_events/    # T4
```

（T2 是修改现有 sketch 的观察实验，不单独立项，记录现象即可。）

---

## 10. 时间安排（5–8 小时）与 Git

| 次 | 内容 | 产出 |
|---|---|---|
| Day 1（1.5h） | 读第 4 节概念 → T1（不看旧代码）→ T2 悬空实验 | `w1_button_led` + 悬空现象笔记 |
| Day 2（1.5h） | T3 双频闪灯 | 两个灯不同频率 + 按钮响应 |
| Day 3（1.5–2h） | T4 事件/长按 + 整合 | 串口事件正确 |
| Day 4（1h） | 自测题 + 笔记 + Git 提交 | 全部验收打勾 |

Git（每完成一个任务提交一次）：

```bash
cd "D:/zhy/ESP32学习"
git add week1/
git commit -m "week1: button LED rewrite, dual blink, button events"
git push
```

---

## 11. 自测题（检查点）

1. 不看教程从零写出 Blink / 按钮控制 LED？
2. `delay()` 和 `millis()` 的区别？`delay()` 在什么地方还能接受？
3. `INPUT`、`INPUT_PULLUP`、`OUTPUT` 各是什么意思？悬空输入会怎样？
4. 按钮为什么要消抖？为什么取 20–50ms？
5. 写出"每隔 500ms 做一次"的三行 `millis()` 套路。
6. 为什么 `millis() - lastTime >= interval` 不怕溢出，而 `millis() >= lastTime + interval` 会出事？
7. 如果 `loop()` 里有一个 `delay(1000)`，按钮响应会变成什么样？

---

## 12. 故障排查

| 现象 | 原因 | 处理 |
|---|---|---|
| 按钮乱跳 / 一次按下触发多次 | 没消抖或消抖窗口太短 | 检查 30ms 稳定窗口逻辑；确认 INPUT_PULLUP |
| 一直读到 0 | 按钮两脚接在同一侧（内部常通） | 换对角脚（week0 踩过的坑） |
| 一直读到 1，按了没反应 | 按钮 / GND 没接上 | 查列号、查插实；INPUT_PULLUP 必须有 GND 回路 |
| 串口没输出 | Serial.begin / 波特率 / USB CDC | 对齐 115200；USB CDC 加 delay(1000) |
| 串口刷屏 | 在 loop 里无条件打印 | 只在状态变化时打印，或用 millis 定时打印 |
| 灯节奏不对 | 用了 delay，或多个任务共用 lastTime | 每任务独立 lastTime；interval 单位是 ms |
| 长按打印多次 | 没加 longPressFired 标志 | 加标志，松手清零 |
| 慢灯（RGB）不亮 | RGB 引脚不是 48 | 改 38 再试（见 week0 说明） |

---

## 13. 本周笔记模板

```markdown
# Week 1 项目日志

## 硬件与接线
- LED：GPIO4 → 330Ω → LED → GND
- 按钮：GPIO5 → GND（INPUT_PULLUP）
- 慢灯：GPIO48 RGB / GPIO6 LED

## T2 悬空实验记录
- 现象：
- 解释：

## T3 思考题
- 把快灯改成 delay(100) 后，慢灯和按钮变成：
- 两个 lastTime 不分开会：

## 本周踩坑
1. 现象 → 原因 → 解决

## 自测（能讲清楚再打勾）
- [ ] delay vs millis
- [ ] 上拉 / 悬空
- [ ] 消抖原理
```

---

## 14. 附录：参考实现（做完挑战后再看）

> 先自己写！写完、验收通过后再对照这里，看差异在哪。以 `w1_*` 文件夹里的代码为准。

### 14.1 `w1_button_led.ino`（T1）

```cpp
// w1_button_led.ino — T1：按钮切换 LED（消抖 + millis 非阻塞 + 串口事件）
const int LED_PIN = 4;
const int BTN_PIN = 5;
const unsigned long DEBOUNCE_MS = 30;

bool ledState = false;
int lastReading = HIGH;      // 内部上拉：未按 = HIGH
int stableState = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(BTN_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("T1 button LED start");
}

void loop() {
  int reading = digitalRead(BTN_PIN);

  if (reading != lastReading) {              // 原始电平有变化，重新计时
    lastChangeMs = millis();
    lastReading = reading;
  }

  if (millis() - lastChangeMs > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;                   // 稳定超过 30ms，认定为一次有效变化
    if (stableState == LOW) {                // 按下
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
      Serial.printf("pressed: LED %s\n", ledState ? "ON" : "OFF");
    } else {                                 // 松开
      Serial.println("released");
    }
  }
}
```

### 14.2 `w1_dual_blink.ino`（T3）

```cpp
// w1_dual_blink.ino — T3：两个不同频率的闪灯 + 按钮随时响应
#define RGB_PIN 48
const int FAST_LED = 4;
const int BTN_PIN = 5;

const unsigned long FAST_MS = 100;
const unsigned long SLOW_MS = 700;
const unsigned long DEBOUNCE_MS = 30;

unsigned long fastLast = 0;
unsigned long slowLast = 0;
bool fastEnabled = true;      // 按钮控制的启停开关
bool fastLedState = false;    // 快灯当前亮灭
bool slowOn = false;          // 慢灯当前亮灭

// 按钮消抖状态
int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
  pinMode(FAST_LED, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);
  neopixelWrite(RGB_PIN, 0, 0, 0);
  Serial.begin(115200);
  Serial.println("T3 dual blink start");
}

void loop() {
  // 任务 1：快灯 100ms 翻转（受按钮启停控制）
  if (millis() - fastLast >= FAST_MS) {
    fastLast = millis();
    if (fastEnabled) {
      fastLedState = !fastLedState;
      digitalWrite(FAST_LED, fastLedState);
    }
  }

  // 任务 2：慢灯（板载 RGB）700ms 切换 绿 / 灭
  if (millis() - slowLast >= SLOW_MS) {
    slowLast = millis();
    slowOn = !slowOn;
    neopixelWrite(RGB_PIN, 0, slowOn ? 64 : 0, 0);
  }

  // 任务 3：按钮（非阻塞消抖）
  int reading = digitalRead(BTN_PIN);
  if (reading != lastReading) {
    lastChangeMs = millis();
    lastReading = reading;
  }
  if (millis() - lastChangeMs > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {
      fastEnabled = !fastEnabled;
      if (!fastEnabled) {
        digitalWrite(FAST_LED, LOW);     // 暂停时把快灯熄灭
        fastLedState = false;
      }
      Serial.printf("fast LED %s\n", fastEnabled ? "ON" : "OFF");
    }
  }
}
```

### 14.3 `w1_button_events.ino`（T4）

```cpp
// w1_button_events.ino — T4：pressed / released / long press 事件
const int BTN_PIN = 5;
const unsigned long DEBOUNCE_MS = 30;
const unsigned long LONG_PRESS_MS = 1000;

int lastReading = HIGH;
int stableState = HIGH;
unsigned long lastChangeMs = 0;

unsigned long pressStartMs = 0;
bool longPressFired = false;

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("T4 button events start");
}

void loop() {
  int reading = digitalRead(BTN_PIN);

  if (reading != lastReading) {
    lastChangeMs = millis();
    lastReading = reading;
  }

  if (millis() - lastChangeMs > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;
    if (stableState == LOW) {                // 按下
      pressStartMs = millis();
      longPressFired = false;
      Serial.println("pressed");
    } else {                                 // 松开
      Serial.println("released");
      longPressFired = false;
    }
  }

  // 长按检测：按下状态 + 满 1 秒 + 尚未触发过
  if (stableState == LOW && !longPressFired &&
      millis() - pressStartMs >= LONG_PRESS_MS) {
    longPressFired = true;
    Serial.println("long press");
  }
}
```

---

## 15. 本周不做 & 参考

**本周不做**（按 12 周计划往后排）：

- PWM / ADC（第 2 周）
- I2C 新传感器、SPI、UART 系统学习（第 3 周）
- Wi-Fi / MQTT（第 5–6 周）

**参考**：

- [Arduino Language Reference: millis()](https://docs.arduino.cc/language-reference/en/functions/time/millis/)
- [Arduino Language Reference: pinMode()](https://docs.arduino.cc/language-reference/en/functions/digital-io/pinMode/)
- [Arduino: Blink Without Delay 教程](https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/)
- [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md)：第 1 周定义与自测
- [week0/README.md](../week0/README.md)：前置环境、引脚地图、面包板基础
