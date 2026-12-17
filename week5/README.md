# Week 5 详细指南：Wi-Fi / HTTP / NTP

> 对应 [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md) 第 5 周（§3 第 5 行 + §4「第 5 周：Wi-Fi / HTTP / NTP」）
> 目标：让 ESP32-S3 连上路由器，拿到 IP 和时间，向公开 API 发 HTTP 请求并解析 JSON；断网能自动重连

| 项目 | 内容 |
|---|---|
| 更新日期 | 2026-12-16 |
| 硬件 | ESP32-S3-N16R8（**只用开发板 + USB，不需要任何外接器件**） |
| 前置 | [week0/README.md](../week0/README.md)（Wi-Fi 扫描已做过）、[week1/README.md](../week1/README.md)（millis 非阻塞、串口） |
| 计划出处 | §3 第 5 行、§4 第 5 周、§7 自测第 5 条的基础 |
| 时长 | 5–8 小时（建议 4 次：1.5 + 1.5~2 + 1.5 + 1.5~2） |
| 代码位置 | 本目录下的 `w5_*` 子文件夹（文件夹名 = .ino 文件名） |
| 顺序说明 | 因 Week 2–4 器件在途，先学 Week 5；**与 Week 2–4 无硬依赖**（详见第 2 节），到货后回补 2→3→4 |

---

## 1. 本周验收总览

| 验收项 | 对应任务 | 状态 |
|---|---|---|
| 连上路由器，串口打印 IP / 网关 / DNS / RSSI / MAC | T1 | [ ] |
| 断网后自动重连，恢复后打印新状态（**检查点 1**） | T2 | [ ] |
| NTP 对时成功，串口打印格式化的北京时间 | T3 | [ ] |
| HTTP GET 天气 API，JSON 解析并打印字段（**检查点 2**） | T4 | [ ] |
| 能回答第 11 节自测题 | — | [ ] |
| 代码与笔记提交 Git（`secrets.h` 不进仓库） | 第 10 节 | [ ] |

---

## 2. 为什么可以先学 Week 5

| 周 | 内容 | Week 5 需要它吗 | 说明 |
|---|---|---|---|
| Week 2 | ADC / PWM | ❌ | Week 5 不碰模拟输入、PWM |
| Week 3 | I2C / SPI / UART、传感器 | ❌ | Week 5 只用板载 Wi-Fi + 串口 |
| Week 4 | 项目 v1 | ⚠️ 软依赖 | 主线里 Week 5 是把 v1 的数据送上网；但 Week 5 的任务本身不需要传感器/继电器 |
| Week 1 | millis / 串口 / 非阻塞 | ✅ | T2 的定时重连要用 millis 思路 |
| Week 0 | 环境、Wi-Fi 扫描 | ✅ 已完成 | 计划「动手 1. Wi-Fi 扫描」= week0 的 `w0_wifi_scan`，不必重做 |

**临时顺序：`0 → 1 → 5（现在） → 2 → 3 → 4（件到货后） → 6 → …`**

---

## 3. 准备

### 3.1 硬件

不需要任何外接器件。可选：用板载 RGB（GPIO48）做状态灯（绿=已连、红=断开），留给 T2 的扩展练习。

### 3.2 软件

- **ArduinoJson** 库（T4 用）：Library Manager 搜 `ArduinoJson`（作者 Benoit Blanchon）安装，v7.x；
- Wi-Fi：**ESP32-S3 只支持 2.4GHz**，5GHz 的 SSID 连不上；没有 2.4G 路由器就用手机开 2.4G 热点。

### 3.3 密码安全（重要）：用 `secrets.h`

这个仓库是公开的 GitHub 仓库，**Wi-Fi 密码绝对不能提交**。每个 `w5_*` sketch 文件夹里放一个 `secrets.h`：

```cpp
// secrets.h — 本地文件，不进 Git
#pragma once
#define WIFI_SSID "你的2.4G-WiFi名"
#define WIFI_PASS "你的Wi-Fi密码"
```

在仓库根目录把 `secrets.h` 加入 `.gitignore`：

```bash
cd "D:/zhy/ESP32学习"
echo "secrets.h" >> .gitignore
```

代码里用 `#include "secrets.h"` 引入（Arduino IDE 会从 sketch 同目录找头文件）。

---

## 4. 核心概念（先读再动手）

### 4.1 STA 模式与 DHCP

- ESP32 的 Wi-Fi 可以当 **STA（station，站点）**——像手机一样去连路由器；也可以当 **AP（access point）**——自己发射热点让别人连。本周全程用 **STA**：`WiFi.mode(WIFI_STA);`
- **DHCP**：`WiFi.begin(ssid, pass)` 之后，路由器用 DHCP 协议自动给板子分配 **IP 地址、子网掩码、网关（路由器）、DNS 服务器**。你不需要手动配置。
- 常用查询：

| API | 得到什么 |
|---|---|
| `WiFi.status()` | 连接状态，`WL_CONNECTED`(3) 才算连上（完整码见第 12 节） |
| `WiFi.localIP()` | 路由器分给板子的 IP |
| `WiFi.gatewayIP()` / `WiFi.dnsIP()` / `WiFi.subnetMask()` | 网关 / DNS / 子网掩码 |
| `WiFi.RSSI()` | 信号强度，单位 dBm（越接近 0 越强） |
| `WiFi.macAddress()` | 板子的 MAC 地址 |
| `WiFi.SSID()` | 当前连着的网络名（密码错误/未连时为空） |

- **RSSI 参考**：-30 ~ -50 很强（同房间）；-50 ~ -70 良好；-70 ~ -80 偏弱；-85 以下接近掉线。
- 注意：`WiFi.begin()` 是**异步**的——调用后要等几百毫秒到几秒才连上，必须用 `WiFi.status()` 轮询等待，不能立刻读 `localIP()`。

### 4.2 HTTP client

HTTP 是一次"请求—响应"：

```text
ESP32 (客户端)                        服务器 (天气 API)
    │  GET /api/weather/... HTTP/1.1      │
    │  ──────────────────────────────────▶│
    │                                      │ 处理请求
    │  ◀────────────────────────────────── │
    │  HTTP/1.1 200 OK                     │
    │  { "data": { ... } }                 │
```

- **方法**：GET（取数据）/ POST（提交数据）等，本周用 **GET**；
- **状态码**：200 成功；404 路径不存在；500 服务器错误；HTTPClient 返回**负数**表示连接层失败（超时、拒绝连接、DNS 失败等）；
- **HTTP vs HTTPS**：HTTPS = HTTP + TLS 加密（端口 443），ESP32 需要 `WiFiClientSecure`（证书校验，或 `setInsecure()` 跳过校验——仅调试）。本周先用 **HTTP 接口**（端口 80）聚焦 GET + JSON，不碰 TLS；
- `HTTPClient` 库是 ESP32 核心自带的：`http.begin(url)` → `http.GET()` → `http.getString()` → `http.end()`。

### 4.3 NTP 与时间

- **NTP**（Network Time Protocol）：互联网时间同步协议，UDP 端口 **123**。ESP32 连上网络后向 NTP 服务器问"现在几点"，校准内部时钟。
- 计算机里时间常用 **epoch**：从 **1970-01-01 00:00:00 UTC** 起的秒数（`time_t` / `time(nullptr)`）。
- **时区**：epoch 是 UTC；北京时间 = UTC+8，POSIX 时区字符串写作 `"CST-8"`（中国无夏令时）。
- ESP32 Arduino 核心的两个 API：
  - `configTzTime("CST-8", "ntp.aliyun.com", "ntp.tencent.com", "pool.ntp.org");` 设置时区和 NTP 服务器（可给多个，自动重试）；
  - `getLocalTime(&timeinfo, 超时毫秒)` 拿 `struct tm` 本地时间；失败返回 false（还没同步到时）。
- 同步需要 1–3 秒；**NTP 依赖有互联网**（路由器能上网）；国内可用 `ntp.aliyun.com` / `ntp.tencent.com` / `ntp.ntsc.ac.cn`。
- 为什么项目中需要时间：日志时间戳、定时任务、TLS 证书有效期校验……

### 4.4 JSON 与 ArduinoJson

- JSON 是"键值对 + 数组"的文本格式：`{ "data": { "wendu": "5", "forecast": [ { "type": "晴" } ] } }`
  - `{ }` = 对象（按 key 取值）；`[ ]` = 数组（按下标取值）；
  - 路径写法：`doc["data"]["wendu"]`、`doc["data"]["forecast"][0]["type"]`。
- ArduinoJson 用法（**v7**）：

```cpp
JsonDocument doc;                                  // v6 写法是 StaticJsonDocument<2048> doc;
DeserializationError err = deserializeJson(doc, payload);
if (err) {
  Serial.printf("JSON 解析失败: %s\n", err.c_str());  // InvalidInput / NoMemory / EmptyInput
} else {
  const char* wendu = doc["data"]["wendu"];         // 字符串字段
  int code = doc["status"];                          // 数字字段
  Serial.println(wendu);
}
```

- 常见错误：响应的不是 JSON（比如返回了 HTML 错误页）→ `InvalidInput`；把整个 JSON 赋给字符串时不要把 `String` 到处拷贝——`const char*` 直接指向 `payload` 内部，零拷贝。
- **字段名以实际返回为准**：解析失败时先把 `payload` 前几百字符打印出来看一眼结构。

### 4.5 非阻塞重连（复用 Week 1 的 millis）

Week 1 的三行套路原样搬过来：

```cpp
if (millis() - lastRetryMs >= RETRY_INTERVAL_MS) {
  lastRetryMs = millis();
  // 尝试重连
}
```

- 不要在 `loop()` 里写 `while (WiFi.status() != WL_CONNECTED)` 死等——那会把整个程序卡住；
- 调试阶段 `setup()` 里短暂阻塞等首连可以接受（超时 15s 放弃）；
- **重试要有间隔**（如 5 秒一次），不要每圈都 `WiFi.begin()`（刷爆路由器、也更连不上）。

---

## 5. T1：连接路由器，打印网络信息

> 计划「动手 2」。计划「动手 1. Wi-Fi 扫描」= week0 的 `w0_wifi_scan`，已完成。

**需求**：

1. `WiFi.mode(WIFI_STA)` → `WiFi.begin(WIFI_SSID, WIFI_PASS)`；
2. 在 `setup()` 里轮询等待连接，**带超时**（如 15s），期间打印 `.`；
3. 连接成功打印：IP、子网掩码、网关、DNS、RSSI、信道、MAC 地址；失败打印 `WiFi.status()` 数字；
4. 凭据从 `secrets.h` 读取（不进 Git）。

**验收**：串口看到一组合理的网络信息（IP 形如 `192.168.x.x`，RSSI 负数 dBm）。

**建议路径**：`week5/w5_wifi_connect/w5_wifi_connect.ino`。

---

## 6. T2：断网 / 重连自动恢复（检查点 1）

**需求**：

1. `loop()` 里**非阻塞**地每 2s 检查一次 `WiFi.status()`；
2. 状态变化时打印事件：`CONNECTED ip=... rssi=...` / `DISCONNECTED (status=...)`；
3. 断线后每 5s 尝试重连一次（`WiFi.disconnect(); WiFi.begin(...)` 或 `WiFi.reconnect()`），打印 `reconnecting...`；
4. 重连成功自动打印新的 IP/RSSI；全程无 `while` 死等、无长 `delay`。

**怎么测**：把路由器/手机热点**关掉 10–20 秒再打开**，看串口：`DISCONNECTED` → 每隔 5s `reconnecting...` → 热点恢复后 `CONNECTED`。

**可选扩展**：用板载 RGB 做状态灯（绿色=已连接，红色=断开，蓝色=重连中）。

**验收**：无需重启板子，网络恢复后自动重新连上。

**建议路径**：`week5/w5_wifi_reconnect/w5_wifi_reconnect.ino`。

---

## 7. T3：NTP 对时

**需求**：

1. 连上 Wi-Fi 后调用 `configTzTime("CST-8", "ntp.aliyun.com", "ntp.tencent.com", "pool.ntp.org")`；
2. 用 `getLocalTime(&timeinfo, 超时)` 等待同步，打印当前北京时间（`YYYY-MM-DD HH:MM:SS`）和星期；
3. `loop()` 里每秒打印一次时间（证明时钟在走）；
4. 同步失败给出明确提示（检查网络、换服务器）。

**验收**：打印的时间与手机时间一致（误差 ≤1s），时区是北京时间。

**建议路径**：`week5/w5_ntp_time/w5_ntp_time.ino`。

---

## 8. T4：HTTP GET + JSON 解析（检查点 2）

**需求**：

1. 装好 **ArduinoJson**；
2. 用 `HTTPClient` 对公开天气 API 发 GET：
   - `http://t.weather.itboy.net/api/weather/city/101010100`（北京；上海 101020100、广州 101280101、深圳 101280601）
   - 备选（时间 JSON，天气 API 不可用时验证解析链路）：`http://quan.suning.com/getSysTime.do`
3. 检查状态码 == 200，否则打印错误码；
4. 用 `deserializeJson` 解析，打印至少 3 个字段（城市、温度、湿度、今日天气类型等）；
5. 解析失败时打印 `err.c_str()` 和响应前 200 字符便于排查；
6. 每 10 秒请求一次即可（别刷接口）。

**验收**：串口正确打印出天气字段（city / 温度 / 湿度 / 今天天气）。

**说明**：免费公开 API 可能变动或限流；如果返回异常，先打印 `payload` 看内容；换 URL 时只需改一个常量。

**建议路径**：`week5/w5_http_json/w5_http_json.ino`。

---

## 9. 目录结构

```text
week5/
├── README.md                  # 本文档
├── w5_wifi_connect/           # T1
├── w5_wifi_reconnect/         # T2
├── w5_ntp_time/               # T3
└── w5_http_json/              # T4
```

每个 sketch 文件夹内另有本地 `secrets.h`（**不进 Git**）。

---

## 10. 时间安排（5–8 小时）与 Git

| 次 | 内容 | 产出 |
|---|---|---|
| Day 1（1.5h） | 读第 4 节 → 建 `secrets.h` + `.gitignore` → T1 | 串口打印 IP/RSSI/MAC |
| Day 2（1.5–2h） | T2 断网重连 → 热点开关实测 | 断网/恢复日志正确 |
| Day 3（1.5h） | T3 NTP 对时 | 串口每秒打印北京时间 |
| Day 4（1.5–2h） | 装 ArduinoJson → T4 HTTP+JSON → 复盘笔记 | 打印天气字段；提交 Git |

Git（提交前先确认 `secrets.h` 不在待提交列表里）：

```bash
cd "D:/zhy/ESP32学习"
git status                      # 确认没有 secrets.h
git add week5/ .gitignore
git commit -m "week5: wifi connect, reconnect, ntp, http json"
git push
```

> ⚠️ 如果 `git status` 里出现了 `secrets.h`，说明 `.gitignore` 没生效——先别提交，检查 `.gitignore` 是否有 `secrets.h`。密码一旦推上 GitHub 就要立刻改密码。

---

## 11. 自测题（检查点）

1. STA 模式和 AP 模式有什么区别？本周用的是哪种？
2. DHCP 给板子分配了哪四样东西？`WiFi.begin()` 之后为什么不能立刻读 `localIP()`？
3. RSSI 单位是什么？-45 和 -80 哪个信号好？
4. 写出 HTTP GET 的基本流程（`begin` → `GET` → 看状态码 → 读响应 → `end`）；HTTPClient 返回负数说明什么？
5. HTTP 和 HTTPS 的区别？本周为什么先用 HTTP？
6. NTP 是什么协议、走什么端口？epoch 从哪一年开始？为什么北京时间要 `"CST-8"`？
7. `deserializeJson` 返回 `InvalidInput` 最常见的原因是什么？怎么排查？
8. 断网重连为什么要非阻塞 + 重试间隔？用 millis 怎么实现？
9. 为什么 Wi-Fi 密码不能提交到 Git？

---

## 12. 故障排查

**`WiFi.status()` 状态码**

| 值 | 名称 | 含义 |
|---|---|---|
| 0 | `WL_IDLE_STATUS` | 空闲 / 正在尝试连接 |
| 1 | `WL_NO_SSID_AVAIL` | 找不到这个 SSID（5GHz？名字错？信号太弱？） |
| 2 | `WL_SCAN_COMPLETED` | 扫描完成 |
| 3 | `WL_CONNECTED` | 已连接 ✓ |
| 4 | `WL_CONNECT_FAILED` | 连接失败（密码错最常见） |
| 5 | `WL_CONNECTION_LOST` | 连接丢失 |
| 6 | `WL_DISCONNECTED` | 未连接 |

| 现象 | 最可能原因 | 处理 |
|---|---|---|
| 一直连不上，status=1 | SSID 不存在 / 只支持 5GHz | 确认 2.4GHz；核对 SSID 大小写和空格 |
| 一直重试，status=4 | 密码错误 | 重新核对密码；手机热点注意密码规则 |
| IP = 0.0.0.0 | DHCP 没拿到地址 | 路由器 DHCP 正常吗；信号太弱就靠近路由器再试 |
| 能连上但 NTP 失败 | 路由器无外网 / NTP 被拦（UDP 123） | 换 `ntp.aliyun.com`、`ntp.ntsc.ac.cn`；确认路由器能上网；耐心等 5–10s |
| NTP 时间差 8 小时 | 时区没设对 | 用 `configTzTime("CST-8", ...)`；不要直接用 UTC epoch 当北京时间 |
| HTTP 返回负数 | 连接失败（DNS/超时/拒绝） | 看具体数字（-1 连接拒绝、-11 超时等）；核对 URL 是否是 `http://` 且有 `/api/...` 路径；确认路由器能上网 |
| HTTP 200 但 JSON 解析 `InvalidInput` | 返回的不是 JSON（HTML 错误页/空响应） | 打印 `payload` 前 200 字符看实际内容；换 API |
| JSON 解析 `NoMemory` | 文档太大（v6 `StaticJsonDocument` 容量不够） | 用 v7 `JsonDocument` 或加大容量 |
| 串口没输出/乱码 | 波特率 115200 没对齐 / USB CDC | 检查监视器波特率；`Serial.begin` 后 `delay(1000)` |
| 重连后不打印 CONNECTED | 状态检测间隔太长或逻辑漏了边沿判断 | 用 `wasConnected` 记录上一次状态，做边沿比较 |
| 泄露了密码 | 把 secrets.h 提交了 | 立即改 Wi-Fi 密码 + 从 git 历史清除；养成先看 `git status` 的习惯 |

---

## 13. 本周笔记模板

```markdown
# Week 5 项目日志

## 环境
- Wi-Fi SSID（2.4G）：____  /  RSSI 实测：____ dBm
- 路由器网关：____  DNS：____

## T1 网络信息
- 板子 IP：____  MAC：____

## T2 断网重连记录
- 关热点 __ 秒，串口现象：
- 恢复后多久重连成功：__ 秒

## T3 NTP
- 服务器：____  首次同步耗时：____ 秒
- 北京时间打印：____

## T4 HTTP + JSON
- API：____  状态码：____
- 解析到的字段：city=____  wendu=____  shidu=____  type=____

## 踩坑
1. 现象 → 原因 → 解决

## 自测（能讲清楚再打勾）
- [ ] STA vs AP / DHCP
- [ ] HTTP GET 流程
- [ ] NTP / epoch / 时区
- [ ] JSON 解析与错误处理
- [ ] 非阻塞重连
```

---

## 14. 附录：参考实现（做完挑战后再看）

> 先自己写！写完、验收通过后再对照这里。所有 sketch 都 `#include "secrets.h"`（第 3.3 节，不进 Git）。

### 14.1 `secrets.h` 模板（每个 w5_* 文件夹放一份）

```cpp
// secrets.h — 本地文件，不要提交到 Git
#pragma once
#define WIFI_SSID "your-2.4g-ssid"
#define WIFI_PASS "your-password"
```

### 14.2 `w5_wifi_connect.ino`（T1）

```cpp
// w5_wifi_connect.ino — T1：STA 连接路由器并打印网络信息
#include <WiFi.h>
#include "secrets.h"

void printWifiInfo() {
  Serial.println("connected!");
  Serial.printf("SSID    : %s\n", WiFi.SSID().c_str());
  Serial.printf("IP      : %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("Subnet  : %s\n", WiFi.subnetMask().toString().c_str());
  Serial.printf("Gateway : %s\n", WiFi.gatewayIP().toString().c_str());
  Serial.printf("DNS     : %s\n", WiFi.dnsIP().toString().c_str());
  Serial.printf("RSSI    : %d dBm\n", WiFi.RSSI());
  Serial.printf("Channel : %d\n", WiFi.channel());
  Serial.printf("MAC     : %s\n", WiFi.macAddress().c_str());
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n=== w5 wifi connect ===");

  WiFi.mode(WIFI_STA);                 // 站点模式：作为客户端连路由器
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("connecting");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    printWifiInfo();
  } else {
    Serial.printf("connect failed, status=%d\n", WiFi.status());
  }
}

void loop() {
  delay(1000);
}
```

### 14.3 `w5_wifi_reconnect.ino`（T2）

```cpp
// w5_wifi_reconnect.ino — T2：非阻塞检测断网 + 自动重连
#include <WiFi.h>
#include "secrets.h"

const unsigned long CHECK_INTERVAL_MS = 2000;   // 每 2s 检查一次
const unsigned long RETRY_INTERVAL_MS = 5000;   // 断线后每 5s 重试一次

unsigned long lastCheckMs = 0;
unsigned long lastRetryMs = 0;
bool wasConnected = false;

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.println("wifi reconnect demo start");
  lastRetryMs = millis();
}

void loop() {
  unsigned long now = millis();

  // 每 2s 检查连接状态，只在状态变化时打印
  if (now - lastCheckMs >= CHECK_INTERVAL_MS) {
    lastCheckMs = now;
    bool connected = (WiFi.status() == WL_CONNECTED);
    if (connected && !wasConnected) {
      Serial.printf("CONNECTED  ip=%s  rssi=%d dBm\n",
                    WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else if (!connected && wasConnected) {
      Serial.printf("DISCONNECTED (status=%d), retry every %lu ms\n",
                    WiFi.status(), RETRY_INTERVAL_MS);
    }
    wasConnected = connected;
  }

  // 断开时每 5s 重试（非阻塞）
  if (WiFi.status() != WL_CONNECTED && now - lastRetryMs >= RETRY_INTERVAL_MS) {
    lastRetryMs = now;
    Serial.println("reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
}
```

### 14.4 `w5_ntp_time.ino`（T3）

```cpp
// w5_ntp_time.ino — T3：NTP 对时，打印北京时间
#include <WiFi.h>
#include <time.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("connecting wifi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\nwifi connected");

  // CST-8 = UTC+8 北京时间；给多个服务器，任何一个通就行
  configTzTime("CST-8", "ntp.aliyun.com", "ntp.tencent.com", "pool.ntp.org");
  Serial.println("NTP configured, waiting for sync...");

  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 10000)) {          // 最多等 10s
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S %A", &timeinfo);
    Serial.printf("local time: %s\n", buf);
    Serial.printf("epoch     : %ld\n", (long)time(nullptr));
  } else {
    Serial.println("NTP sync failed (检查外网 / UDP 123 / 换服务器)");
  }
}

void loop() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 100)) {            // 已同步后读取很快
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &timeinfo);
    Serial.println(buf);
  } else {
    Serial.println("time not synced yet");
  }
  delay(1000);
}
```

### 14.5 `w5_http_json.ino`（T4）

```cpp
// w5_http_json.ino — T4：HTTP GET 天气 API + ArduinoJson 解析
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

// 城市代码：北京 101010100 上海 101020100 广州 101280101 深圳 101280601
// 备选 JSON（时间）：http://quan.suning.com/getSysTime.do
const char* WEATHER_URL = "http://t.weather.itboy.net/api/weather/city/101010100";

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("connecting wifi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\nwifi connected");
}

void loop() {
  HTTPClient http;
  http.setTimeout(5000);
  http.begin(WEATHER_URL);

  int code = http.GET();
  Serial.printf("HTTP status: %d\n", code);

  if (code == 200) {
    String payload = http.getString();
    Serial.printf("payload length: %u\n", payload.length());

    JsonDocument doc;                                   // ArduinoJson v7（v6 用 StaticJsonDocument<2048>）
    DeserializationError err = deserializeJson(doc, payload);
    if (err) {
      Serial.printf("JSON parse failed: %s\n", err.c_str());
      Serial.println(payload.substring(0, 200));        // 看实际返回了什么
    } else {
      const char* city     = doc["cityInfo"]["city"];
      const char* wendu    = doc["data"]["wendu"];
      const char* shidu    = doc["data"]["shidu"];
      const char* today    = doc["data"]["forecast"][0]["type"];
      Serial.printf("city : %s\n", city  ? city  : "?");
      Serial.printf("temp : %s C\n", wendu ? wendu : "?");
      Serial.printf("humid: %s\n", shidu ? shidu : "?");
      Serial.printf("today: %s\n", today ? today : "?");
    }
  } else {
    Serial.printf("HTTP GET failed: %d\n", code);
  }

  http.end();
  delay(10000);                                         // 10s 一次，别刷接口
}
```

### 14.6 备选 JSON（苏宁时间 API）解析片段

天气 API 不可用时，换这个 URL 验证"GET + JSON 解析"链路：

```cpp
// http://quan.suning.com/getSysTime.do  返回如 {"sysTime2":"2026-12-16 12:00:00","sysTime1":"20261216120000"}
const char* url = "http://quan.suning.com/getSysTime.do";
// 解析后：const char* t = doc["sysTime2"];  Serial.println(t);
```

> 免费接口随时可能变化或限流；重点是**流程**（GET → 状态码 → 取响应 → 解析 → 容错），接口只是练习素材。

---

## 15. 本周不做 & 参考

**本周不做**：

- MQTT、Home Assistant（Week 6）；
- 传感器 / ADC / PWM / I2C 新器件（等件到货后回补 Week 2 → 3 → 4）；
- OTA、mDNS、NVS（Week 7）；
- HTTPS/TLS 证书校验（先走 HTTP；产品化时再用 `WiFiClientSecure`）。

**参考**：

- [Arduino-ESP32 WiFi 库文档](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/wifi.html)
- [Arduino-ESP32 HTTPClient 文档](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/http_client.html)
- [ArduinoJson 官方文档](https://arduinojson.org/)
- [esp32-s3-learning-plan.md](../esp32-s3-learning-plan.md)：第 5 周定义
- [week0/README.md](../week0/README.md)（Wi-Fi 扫描）、[week1/README.md](../week1/README.md)（millis）
