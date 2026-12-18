# Week 2 详细指南：ADC / PWM（模拟世界）

> 对应 [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md) 第 2 周（§3 第 2 行 + §4「第 2 周：ADC / PWM」）
> 目标：**ADC 把电压读成数字（输入）**，**PWM 把数字变成"模拟量"（输出）**，并第一次读真实模拟传感器、按校准换算物理量

| 项目 | 内容 |
|---|---|
| 更新日期 | 2026-12-17 |
| 硬件 | ESP32-S3-N16R8 + 10kΩ 电位器 + 光敏模块 + 电容式土壤湿度传感器 + 外接 LED + 330Ω |
| 前置 | [week0/README.md](../week0/README.md)、[week1/README.md](../week1/README.md)（millis 非阻塞） |
| 计划出处 | §3 第 2 行、§4 第 2 周 |
| 时长 | 5–8 小时（建议 4 次：1.5–2 + 1.5 + 1.5–2 + 1） |
| 代码位置 | 本目录下的 `w2_*` 子文件夹（文件夹名 = .ino 文件名） |
| 说明 | 本周是器件到货后回补的一周；Week 5 已完成，不影响本周 |

---

## 1. 本周验收总览

| 验收项 | 对应任务 | 状态 |
|---|---|---|
| 电位器读 ADC：打印 raw (0–4095) / mV / 百分比 | T1 | [ ] |
| 能解释 0–4095 对应 0–3.3V（以及默认 11dB 衰减 ~0–3.1V） | T1、第 4.1–4.2 节 | [ ] |
| PWM 让 LED 渐亮渐暗；电位器控制 LED 亮度 | T2 | [ ] |
| 读光敏 + 土壤传感器 raw 值，并完成两点校准换算 % | T3 | [ ] |
| 串口绘图器看到两条实时曲线（或 OLED 显示） | T4 | [ ] |
| 能回答第 11 节自测题 | — | [ ] |
| 代码与笔记提交 Git | 第 10 节 | [ ] |

---

## 2. 本周定位

Week 0–1 处理的是**数字世界**（0/1 电平）；本周第一次进入**模拟世界**：

```text
                  ┌──────────── ESP32-S3 ────────────┐
 电压 0~3.3V ──▶ │ ADC（analogRead）──▶ 数字 0~4095  │  输入：读传感器/电位器
 数字 0~255  ──▶ │ PWM（LEDC）──▶ 等效平均电压/亮度  │  输出：调光/调速
                  └──────────────────────────────────┘
```

- **ADC**（Analog-to-Digital Converter）：把引脚上的电压变成数字；
- **PWM**（Pulse-Width Modulation）：用"开关得足够快地切换"，让平均电压/亮度"看起来"连续可调；
- **传感器换算**：raw 值 → 物理量（%，lux，°C……），需要用传感器手册/数据或两点校准。

和前两周的关系：T2 的 PWM 调光仍然用 week1 的 LED（GPIO4）；串口打印沿用 week0；**不涉及** I2C 新传感器（Week 3 的 BME280）。

---

## 3. 硬件与接线

### 3.1 器件清单

| 器件 | 用途 |
|---|---|
| 10kΩ 电位器（3 脚） | T1 / T2 / T4：产生 0–3.3V 连续可调电压 |
| 光敏电阻模块（带 AO 输出） | T3：光照读值 |
| 电容式土壤湿度传感器（AOUT） | T3：土壤湿度 |
| 外接 LED + 330Ω | T2：PWM 调光（沿用 week1 的接法） |
| 面包板 + 杜邦线（公对母接模块） | |
| SSD1306 OLED（可选） | T4 可选显示 |

### 3.2 引脚分配（全部用 ADC1）

| 用途 | 引脚 | 说明 |
|---|---|---|
| 电位器中间脚（wiper） | **GPIO7** | ADC1_CH6 |
| 光敏模块 AO | **GPIO2** | ADC1_CH1 |
| 土壤传感器 AOUT | **GPIO10** | ADC1_CH9 |
| PWM LED | **GPIO4** | 沿用 week1 外接 LED + 330Ω |
| OLED（可选） | SDA=GPIO8, SCL=GPIO9 | 沿用 week0 |

> **为什么不用 GPIO11–20（ADC2）**：ESP32-S3 的 ADC2 和 Wi-Fi 共用资源，开 Wi-Fi 时读数不可靠。本周全部用 **ADC1（GPIO1–10）**。
> 避开的引脚：GPIO26–32（Flash）、33–37（PSRAM）、19/20（USB）、0/3/45/46（Strapping）。

### 3.3 接线示意

**电位器**（3 脚，中间是滑动端 wiper）：

```text
              电位器（10kΩ）
        ┌──────────────────────┐
 3V3 ───┤ 外侧脚        外侧脚 ├─── GND
        │        中间脚        │
        └──────────┬───────────┘
                   │ 滑动端（wiper）
                   ▼
                 GPIO7
```

> 外侧两脚接 3V3 / GND 的顺序可以互换（只影响拧的方向，不影响范围）。**中间脚一定接 GPIO7**。

**光敏模块**（4 针模块：VCC / GND / DO / AO；本周只用 AO）：

```text
VCC ── 3V3
GND ── GND
AO  ── GPIO2      （DO 是比较器数字输出，不接）
```

**电容式土壤湿度传感器**（3 针：VCC / GND / AOUT）：

```text
VCC  ── 3V3
GND  ── GND
AOUT ── GPIO10
```

**PWM LED**（沿用 week1）：

```text
GPIO4 ──[330Ω]──▶|── GND      （长脚朝 GPIO 侧）
```

安全提醒：ESP32-S3 是 3.3V 逻辑，模拟输入**不能超过 3.3V**；模块用 3.3V 供电（两种模块都支持 3.3V）；改线前拔 USB；土壤探头插入水里不要超过板上的刻度线。

---

## 4. 核心概念（先读再动手）

### 4.1 ADC 分辨率：0–4095 怎么来的

- ESP32-S3 的 ADC 默认 **12 位**：`analogRead()` 返回 **0–4095**（2¹² = 4096 个台阶）。
- 理想线性换算：

```text
电压(V) = raw × 3.3 / 4095
raw 值  = 电压(V) × 4095 / 3.3
```

- 每个台阶（1 LSB）≈ 3.3V / 4096 ≈ **0.8 mV**——这就是分辨率。
- 例：raw = 2048 → 约 1.65V；raw = 4095 → 约 3.3V。
- ⚠️ 实际上 ESP32-S3 的 ADC 不是完美线性，且默认 11dB 衰减量程约 0–3.1V（见 4.2）：**3.3V 拧到底时 raw 会饱和在 4095**（对应约 3.1V）。精确电压用 `analogReadMilliVolts(pin)`（内部用 eFuse 校准，返回毫伏）。
- `analogReadResolution(12)` 可改分辨率（默认就是 12 位，写出来只是明确）。

### 4.2 ADC 衰减（attenuation）

电压太高会超过 ADC 量程（变成 4095 饱和），衰减就是把输入电压按比例"缩小"后再给 ADC 量。ESP32-S3 的四档（约值，以数据手册为准）：

| 枚举 | 衰减 | 可测范围（约） |
|---|---|---|
| `ADC_0db` | 0 dB | 0 ~ 0.95 V |
| `ADC_2_5db` | 2.5 dB | 0 ~ 1.25 V |
| `ADC_6db` | 6 dB | 0 ~ 1.75 V |
| **`ADC_11db`**（默认） | ~12 dB | **0 ~ 3.1 V** |

- 默认是 `ADC_11db`，量程最大，适合 0–3.3V 的传感器；
- 需要更高精度读小电压（比如 0–1V）时，可以把衰减调小、让信号占满量程；
- API：`analogSetAttenuation(ADC_11db);`（全局）或 `analogSetPinAttenuation(pin, ADC_6db);`（单个引脚）；
- 3.3V 供电的电位器拧到底时电压 3.3V > 3.1V 会饱和在 4095——正常现象，不是坏了。

### 4.3 PWM：占空比、频率、分辨率

PWM 在一根引脚上快速开关：

```text
一个周期（周期 = 1/频率）
高电平 ──┐    ┌────┐    ┌────
         │    │    │    │
低电平 ──┘────┘    └────┘
         ├────┤
         高电平时间 = duty / 最大duty × 周期
```

- **占空比（duty cycle）** = 高电平时间 / 周期。50% 占空比在 3.3V 上"等效平均电压"= 1.65V；
- **频率** = 每秒多少个周期。LED 调光要高于人眼闪烁感知（> ~100Hz），常用 **1–5kHz**；
- **分辨率** = duty 的位数：8 位 → duty 0–255（256 级）；ESP32-S3 的 LEDC 最高支持 **14 位**（16384 级）；
- ESP32 的 PWM 由 **LEDC** 硬件外设产生，不占 CPU；
- Arduino-ESP32 核心 **3.x / 4.x** 的 API（你的核心是 4.0.0）：

```cpp
ledcAttach(pin, freq, resolution);   // 绑定引脚：如 ledcAttach(4, 5000, 8)
ledcWrite(pin, duty);                // 设置占空比：8 位时 0–255
ledcDetach(pin);                     // 释放引脚
```

- （旧的 2.x API `ledcSetup(channel,...) + ledcAttachPin()` 已过时，网上老教程很多，注意版本。）
- 也提供 `analogWrite(pin, 0–255)` 便捷封装，但学习阶段建议直接用 `ledcAttach`，把频率和分辨率说清楚。
- 人眼对亮度感知是非线性的：duty 从 0→255 均匀增加时，主观亮度会"前段变化快、后段变化慢"，这是正常的。

### 4.4 传感器换算：raw → 物理量

分两类情况：

1. **手册给了明确线性关系**（比如某温度传感器：10mV/°C + 500mV 偏置）：直接按公式算：
   `T(°C) = (mV − 500) / 10`。这就是"根据传感器手册换算物理量"。
2. **便宜模块没有绝对手册曲线**（光敏模块、电容土壤模块）：用**两点校准**：
   - 记两个已知点的 raw 值（例如"全黑"和"强光"；"空气中"和"浸水里"）；
   - 用线性映射 `map(raw, raw_min, raw_max, 0, 100)` 得到 0–100% 的相对值；
   - 用 `constrain(x, 0, 100)` 限制在范围内。
   - 校准值**因模块而异**，必须自己测；`map()` 支持 `in_min > in_max` 的反向映射（方向反了就把两个校准值对调）。

---

## 5. T1：电位器读 ADC

**接线**：电位器外侧两脚 3V3 / GND，中间脚 → GPIO7（第 3.3 节）。

**需求**：

1. 12 位、`ADC_11db`（默认）；
2. 每 200ms 打印一次：`raw`（0–4095）、`mV`（`analogReadMilliVolts`）、百分比；
3. 拧旋钮观察：raw 应该从 ~0 平滑变化到 4095；拧到底附近停在 4095（饱和）；
4. **衰减实验**：临时改 `analogSetAttenuation(ADC_0db)`，再拧——raw 在约 0.95V 时就饱和 4095；改回 `ADC_11db` 恢复满量程。把现象记进笔记。

**验收**：能解释 raw 与电压的换算；能说出默认衰减和饱和的原因；能说出 `analogReadMilliVolts` 和 `analogRead` 的区别。

**建议路径**：`week2/w2_pot_adc/w2_pot_adc.ino`。

---

## 6. T2：PWM 调 LED 亮度

**电路**：沿用 week1 的 GPIO4 → 330Ω → LED → GND。

**第一步：呼吸灯**（`w2_pwm_fade`）

- `ledcAttach(4, 5000, 8)`：5kHz、8 位；
- duty 从 0 渐变到 255 再渐变回 0；
- 观察：光滑渐亮渐暗，不闪。
- 小实验：把频率改成 100Hz → 边缘移动时会看到闪烁；改回 5000Hz 消失。理解"频率"的意义。

**第二步：电位器调光**（`w2_pot_pwm`）

- T1 读电位器 raw（0–4095）→ `map(raw, 0, 4095, 0, 255)` 得到 duty → `ledcWrite(4, duty)`；
- 拧旋钮，LED 亮度连续变化；
- 串口每 200ms 打印 `raw` / `duty`（用 `millis()` 控制，别刷屏）。

**验收**：呼吸灯平滑；电位器从一端拧到另一端，LED 从灭到最亮连续变化。
**思考**：8 位 50% 占空比的等效平均电压是多少？（1.65V）；为什么频率不能用 50Hz？

**建议路径**：`week2/w2_pwm_fade/w2_pwm_fade.ino`、`week2/w2_pot_pwm/w2_pot_pwm.ino`。

---

## 7. T3：光敏 / 土壤传感器读值 + 换算

**接线**：光敏 AO → GPIO2；土壤 AOUT → GPIO10（第 3.3 节）。

**步骤**：

1. **先看原始值**：分别遮住光敏、用手机手电照；把土壤探头放空气中、再插入一杯水中（别超过刻度线）。记下各状态的 raw 值；
2. **填校准常量**：把测得的值填进代码顶部 4 个常量（`LIGHT_DARK_RAW` / `LIGHT_BRIGHT_RAW` / `SOIL_DRY_RAW` / `SOIL_WET_RAW`）——哪个大哪个小按实测填，`map()` 支持反向；
3. **换算百分比**：`map(raw, min, max, 0, 100)` + `constrain(..., 0, 100)`；
4. 串口打印 `raw`、`mV`、百分比。

**验收**：

- 遮光/照光时百分比方向正确（越亮越高，或按模块实际方向）；
- 土壤干/湿变化明显；
- 能说出：为什么不同模块要用不同的校准值？为什么不能把 raw 直接当"湿度%"？

**建议路径**：`week2/w2_sensors/w2_sensors.ino`。

---

## 8. T4：串口绘图器（或 OLED 显示）

> 计划「动手 4. 串口画简单曲线（或 OLED 显示）」。

**方式 A：Arduino IDE 的 Serial Plotter（串口绘图器）**

1. Arduino IDE 菜单 `Tools → Serial Plotter`（需开着的串口监视器先关掉）；
2. 波特率选 **115200**；
3. 代码每 50–100ms 打印一行，多路值用逗号或空格分隔：

```cpp
Serial.printf("%d,%d\n", potRaw, lightRaw);        // 一定支持：两条线（无标签）
// 或尝试带标签格式（IDE 2.x 支持）：Serial.printf("pot:%d,light:%d\n", ...);
```

4. 拧电位器、遮光/照光，看曲线实时变化。

**方式 B（可选）：OLED 显示**

- 用 U8g2 画一个进度条：`drawFrame`（边框）+ `drawBox`（填充宽度按比例）；
- 或直接显示数值（英文/数字，避免再踩中文字体占 Flash 的坑——已用 Partition Scheme 3MB 的话另说）。

**验收**：绘图器里有两条曲线实时响应旋钮和光照（或 OLED 显示正常）。

**建议路径**：`week2/w2_plotter/w2_plotter.ino`。

---

## 9. 目录结构

```text
week2/
├── README.md              # 本文档
├── w2_pot_adc/            # T1
├── w2_pwm_fade/           # T2 呼吸灯
├── w2_pot_pwm/            # T2 电位器调光
├── w2_sensors/            # T3 光敏 + 土壤换算
└── w2_plotter/            # T4 串口绘图器
```

---

## 10. 时间安排（5–8 小时）与 Git

| 次 | 内容 | 产出 |
|---|---|---|
| Day 1（1.5–2h） | 读第 4 节 → 接电位器 → T1（含衰减实验） | 串口 raw/mV/百分比 随旋钮变化 |
| Day 2（1.5h） | T2 呼吸灯 + 电位器调光 | 亮度连续可调 |
| Day 3（1.5–2h） | 接光敏/土壤 → T3 两点校准 | 百分比合理变化 |
| Day 4（1h） | T4 绘图器/OLED → 自测 + 笔记 + Git | 曲线；提交提交 |

Git：

```bash
cd "D:/zhy/ESP32学习"
git add week2/
git commit -m "week2: adc, pwm, sensors, plotter"
git push
```

---

## 11. 自测题（检查点）

1. 12 位 ADC 的 0–4095 怎么对应 0–3.3V？一个 LSB 大约多少 mV？
2. 电位器拧到底读到 4095 而不是 4096，为什么？默认衰减下"满量程"对应的电压是多少？
3. ADC 衰减（attenuation）是干什么的？`ADC_0db` 和 `ADC_11db` 的量程差别？
4. ADC1 和 ADC2 的引脚范围？为什么开 Wi-Fi 后不用 ADC2？
5. PWM 的**占空比、频率、分辨率**各是什么？8 位、50% 占空比在 3.3V 上的等效平均电压是多少？
6. `ledcAttach(4, 5000, 8)` 三个参数分别是什么？`ledcWrite(4, x)` 的 x 范围？
7. 为什么 LED 调光频率要用 kHz 级而不是 50Hz？
8. 传感器换算为什么不能直接把 raw 当"%"? 两点校准的步骤是什么？
9. 电容式土壤传感器比电阻式好在哪里？

---

## 12. 故障排查

| 现象 | 最可能原因 | 处理 |
|---|---|---|
| 读数一直是 0 | AO/AOUT 没接到 GPIO；模块没供电；GND 没共地 | 查接线；万用表量 AO 对 GND 有电压吗 |
| 读数一直是 4095 | 接错线（信号接到了 3V3）；衰减调太小；电位器接错脚 | 核对中间脚→GPIO；`analogSetAttenuation(ADC_11db)` |
| 电位器拧半圈都不变，另一边还行 | 外侧脚没接 3V3/GND；把引脚插成了别的脚 | 重新对照第 3.3 节 |
| 读数抖动 ±几十 | 模拟输入噪声、杜邦线长、未共地 | 线短一点、共地；可做滑动平均滤波 |
| 光敏/土壤读数方向相反 | 不同模块 AO 方向可能相反 | 交换两个校准常量（map 支持反向） |
| PWM LED 不亮 | `ledcAttach` 失败/引脚不对/duty=0 | 打印 `ledcAttach` 返回值；确认 GPIO4 接线；duty 是否 >0 |
| PWM 灯闪烁或亮度不平滑 | 频率太低；只改了 resolution 没改 duty 范围 | 频率 5kHz；8 位时 duty 0–255 |
| 编译报 `ledcSetup` 未定义 | 用了旧版 2.x 教程的 API | 你的核心是 4.0.0：改用 `ledcAttach(pin, freq, res)` + `ledcWrite(pin, duty)` |
| 串口绘图器没有曲线 | 波特率不对；打印格式有杂字；打印太快/太慢 | 115200；每行只有数字用 `,` 或空格分隔；50–100ms 一行 |
| 土壤传感器读数跳变 | 探头接触不良；供电 5V/3.3V 混用 | 换 3.3V 供电；插稳；避免手碰引脚 |

---

## 13. 本周笔记模板

```markdown
# Week 2 项目日志

## 引脚
- 电位器 → GPIO7；光敏 AO → GPIO2；土壤 AOUT → GPIO10；LED → GPIO4

## T1 电位器
- 拧到底 raw = ___，拧到底另一端 raw = ___
- ADC_0db 下饱和时的 raw = ___（此时 mV = ___）

## T2 PWM
- 频率 5000Hz / 8 位；100Hz 时的现象：
- 电位器调光的 raw→duty 映射：

## T3 传感器两点校准（实测）
- 光敏：全黑 raw = ___，强光 raw = ___
- 土壤：空气 raw = ___，水中 raw = ___
- 换算公式：

## 踩坑
1. 现象 → 原因 → 解决

## 自测（能讲清楚再打勾）
- [ ] 0–4095 对应电压 / 1 LSB
- [ ] 衰减与量程
- [ ] PWM 占空比 / 频率 / 分辨率
- [ ] 传感器两点校准
```

---

## 14. 附录：参考实现（做完挑战后再看）

### 14.1 `w2_pot_adc.ino`（T1）

```cpp
// w2_pot_adc.ino — T1：电位器读 ADC（raw / mV / 百分比）
const int POT_PIN = 7;   // 电位器中间脚 → GPIO7（ADC1_CH6）

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);          // 默认 12 位（0–4095），写出来更明确
  analogSetAttenuation(ADC_11db);    // 默认 11dB，量程约 0–3.1V
  Serial.println("pot adc start, turn the knob");
}

void loop() {
  int raw = analogRead(POT_PIN);              // 0..4095
  int mv  = analogReadMilliVolts(POT_PIN);    // 校准后的毫伏值
  float percent = raw * 100.0f / 4095.0f;
  Serial.printf("raw=%4d  mV=%4d  percent=%5.1f%%\n", raw, mv, percent);
  delay(200);
}
```

衰减实验：临时把 `analogSetAttenuation(ADC_11db)` 改成 `ADC_0db`，再拧电位器——量程只有约 0.95V，超过就饱和在 4095。看完记得改回来。

### 14.2 `w2_pwm_fade.ino`（T2 呼吸灯）

```cpp
// w2_pwm_fade.ino — T2：LEDC PWM 让 LED 渐亮渐暗
const int LED_PIN = 4;
const int PWM_FREQ = 5000;    // 5 kHz，看不到闪烁
const int PWM_RES  = 8;       // 8 位 → duty 0..255

void setup() {
  Serial.begin(115200);
  bool ok = ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);  // core 3.x/4.x API
  Serial.printf("ledcAttach: %s\n", ok ? "OK" : "FAILED");
}

void loop() {
  for (int duty = 0; duty <= 255; duty++) {
    ledcWrite(LED_PIN, duty);
    delay(5);
  }
  for (int duty = 255; duty >= 0; duty--) {
    ledcWrite(LED_PIN, duty);
    delay(5);
  }
}
```

> 这个演示用 `delay(5)` 控制渐变节奏可以接受；接入其它任务时换成 `millis()`（Week 1 的套路）。

### 14.3 `w2_pot_pwm.ino`（T2 电位器调光）

```cpp
// w2_pot_pwm.ino — T2 进阶：电位器控制 LED 亮度（ADC → PWM）
const int POT_PIN = 7;
const int LED_PIN = 4;
const int PWM_FREQ = 5000;
const int PWM_RES  = 8;        // duty 0..255

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
}

void loop() {
  int raw = analogRead(POT_PIN);                 // 0..4095
  int duty = map(raw, 0, 4095, 0, 255);          // 0..255
  duty = constrain(duty, 0, 255);
  ledcWrite(LED_PIN, duty);

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 200) {
    lastPrint = millis();
    Serial.printf("raw=%d duty=%d\n", raw, duty);
  }
  delay(20);
}
```

### 14.4 `w2_sensors.ino`（T3 光敏 + 土壤两点换算）

```cpp
// w2_sensors.ino — T3：光敏 + 电容土壤传感器读值 + 两点校准
const int LIGHT_PIN = 2;    // 光敏模块 AO → GPIO2（ADC1_CH1）
const int SOIL_PIN  = 10;   // 土壤传感器 AOUT → GPIO10（ADC1_CH9）

// 两点校准值：先看实测 raw，再把实际测到的值填进来（方向按实测，map 支持反向）
const int LIGHT_DARK_RAW   = 0;      // 遮光时 raw
const int LIGHT_BRIGHT_RAW = 4095;   // 强光时 raw
const int SOIL_DRY_RAW     = 4095;   // 空气中 raw
const int SOIL_WET_RAW     = 0;      // 水中 raw

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  Serial.println("sensors start");
}

void loop() {
  int lightRaw = analogRead(LIGHT_PIN);
  int soilRaw  = analogRead(SOIL_PIN);

  int lightPct = map(lightRaw, LIGHT_DARK_RAW, LIGHT_BRIGHT_RAW, 0, 100);
  lightPct = constrain(lightPct, 0, 100);

  int soilPct = map(soilRaw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100);
  soilPct = constrain(soilPct, 0, 100);

  Serial.printf("light raw=%4d (%3d%%)   soil raw=%4d (%3d%%)\n",
                lightRaw, lightPct, soilRaw, soilPct);
  delay(500);
}
```

### 14.5 `w2_plotter.ino`（T4 串口绘图器）

```cpp
// w2_plotter.ino — T4：串口绘图器两路曲线（电位器 + 光敏）
const int POT_PIN   = 7;
const int LIGHT_PIN = 2;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop() {
  int pot   = analogRead(POT_PIN);
  int light = analogRead(LIGHT_PIN);

  // 纯数字两列（一定支持）；IDE 2.x 也支持 "label:value" 标签格式
  Serial.printf("%d,%d\n", pot, light);
  // Serial.printf("pot:%d,light:%d\n", pot, light);
  delay(50);
}
```

（可选 OLED 进度条片段：`u8g2.drawFrame(0, 10, 128, 12); u8g2.drawBox(0, 10, lightRaw * 128 / 4095, 12);`）

---

## 15. 本周不做 & 参考

**本周不做**：

- 新的 I2C 传感器（BME280）、SPI/UART（Week 3）
- Wi-Fi / MQTT（Week 5 已学；Week 6 等项目 v1 完成再做）
- OTA / NVS（Week 7）

**参考**：

- [Arduino Reference: analogRead()](https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/)
- [Arduino-ESP32 ADC API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html)
- [Arduino-ESP32 LEDC (PWM) API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html)
- [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md)：第 2 周定义
- [week1/README.md](../week1/README.md)：millis 非阻塞
