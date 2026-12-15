# Home Assistant 入门与实战指南（2026）

> 面向有 Arduino / 嵌入式基础、想把设备接入自动化平台的学习者
> 基于 2026 年的 Home Assistant 生态与我们的对话整理

| 项目 | 内容 |
|---|---|
| 更新日期 | 2026-12-09 |
| 读者 | 有 Arduino 基础、正在学习智能硬件 / 智能家居的开发者 |
| 语言 | 中文为主，保留英文术语 |
| 定位 | 入门 + 实战 + 选型参考，不是官方文档替代品 |
| 说明 | 版本、价格、硬件支持会变化；动手前以官方文档为准 |

---

## 0. 术语速查（先看这里）

> 这份文档缩写很多。先扫一眼这张表，遇到不认识的再回来查；更完整的解释在文末 **第 15 节：术语表**。

### 0.1 平台与架构

| 缩写 / 术语 | 全称 / 含义 | 一句话解释 |
|---|---|---|
| **HA** | Home Assistant | 开源家庭自动化平台，本文主角 |
| **HAOS** | Home Assistant OS | 官方完整系统镜像，自带 Supervisor 和 Add-ons |
| **Core** | Home Assistant Core | HA 的 Python 应用本体 |
| **Supervisor** | — | HAOS 里的管理器，负责 Add-ons、备份、更新 |
| **Add-on** | 附加组件 | HAOS 上跑的容器服务（Mosquitto、ESPHome、Node-RED 等） |
| **Integration** | 集成 | HA 接入某类设备/服务的插件 |
| **Entity** | 实体 | 设备的一个能力/状态，如 `sensor.temperature` |
| **Device** | 设备 | 物理/逻辑设备 |
| **Area** | 区域 | 空间分组（客厅、菜园） |
| **Automation** | 自动化 | Trigger → Condition → Action |
| **Script** | 脚本 | 可复用的动作序列 |
| **Scene** | 场景 | 一组实体状态快照 |
| **Helper** | 辅助 | timer、input_boolean、input_number 等 |
| **Lovelace** | — | HA 的仪表盘系统 |
| **HACS** | Home Assistant Community Store | 社区扩展商店（自定义集成/卡片/主题） |
| **Recorder** | — | HA 的历史数据库（默认 SQLite） |
| **Jinja2** | — | HA 模板使用的 Python 模板引擎 |

### 0.2 硬件与芯片

| 缩写 / 术语 | 全称 / 含义 | 一句话解释 |
|---|---|---|
| **MCU** | Microcontroller Unit | 微控制器：CPU + Flash + RAM + 外设 |
| **MPU** | Microprocessor Unit | 微处理器：带 MMU、跑 Linux |
| **SoC** | System on Chip | 片上系统 |
| **GPIO** | General-Purpose Input/Output | 通用输入输出引脚 |
| **ADC** | Analog-to-Digital Converter | 模拟转数字 |
| **PWM** | Pulse-Width Modulation | 脉宽调制，控制电机/LED |
| **I2C** | Inter-Integrated Circuit | 两线制总线 |
| **SPI** | Serial Peripheral Interface | 高速四线制总线 |
| **UART** | Universal Asynchronous Receiver/Transmitter | 串口 |
| **RTOS** | Real-Time Operating System | 实时操作系统内核（FreeRTOS / Zephyr） |
| **OTA** | Over-The-Air | 无线升级固件 |
| **SRAM** | Static RAM | 芯片内部高速内存，掉电丢 |
| **PSRAM** | Pseudo Static RAM | 外部伪静态 RAM，容量大但比 SRAM 慢 |
| **Flash** | — | 非易失存储，放代码/固件 |

### 0.3 网络与协议

| 缩写 / 术语 | 全称 / 含义 | 一句话解释 |
|---|---|---|
| **MQTT** | Message Queuing Telemetry Transport | 轻量级发布/订阅消息协议 |
| **Broker** | — | MQTT 消息中转站（如 Mosquitto） |
| **QoS** | Quality of Service | MQTT 消息可靠性等级 0/1/2 |
| **LWT** | Last Will and Testament | MQTT 遗嘱消息，掉线时自动发布 |
| **MQTT Discovery** | — | 设备向 HA 自动注册实体/能力的约定 |
| **TCP/IP** | Transmission Control Protocol / Internet Protocol | 互联网基础协议栈 |
| **UDP** | User Datagram Protocol | 无连接传输协议 |
| **HTTP / HTTPS** | HyperText Transfer Protocol (Secure) | 网页协议 |
| **SSH** | Secure Shell | 加密远程登录 |
| **TLS** | Transport Layer Security | 加密传输层 |
| **mDNS** | Multicast DNS | 局域网自动发现（`homeassistant.local`） |
| **DHCP** | Dynamic Host Configuration Protocol | 自动分配 IP |
| **VLAN** | Virtual LAN | 虚拟局域网隔离 |
| **VPN** | Virtual Private Network | 虚拟专用网，远程安全访问 |
| **2FA** | Two-Factor Authentication | 双因素认证 |
| **API** | Application Programming Interface | 应用编程接口 |

### 0.4 智能家居协议

| 缩写 / 术语 | 全称 / 含义 | 一句话解释 |
|---|---|---|
| **ESPHome** | — | ESP32/ESP8266 的 YAML 固件框架 |
| **Zigbee** | — | 低功耗 mesh 协议 |
| **Z-Wave** | — | 低功耗 mesh 协议 |
| **Matter** | — | 跨品牌智能家居应用层标准 |
| **Thread** | — | 基于 802.15.4 的 IPv6 mesh 网络 |
| **ZHA** | Zigbee Home Automation | HA 内置的 Zigbee 集成 |
| **Zigbee2MQTT** | — | 把 Zigbee 设备桥接到 MQTT 的网关软件 |

### 0.5 部署与配置

| 缩写 / 术语 | 全称 / 含义 | 一句话解释 |
|---|---|---|
| **Docker** | — | 容器化运行环境 |
| **VM** | Virtual Machine | 虚拟机 |
| **NAS** | Network Attached Storage | 网络存储设备 |
| **SSD** | Solid-State Drive | 固态硬盘 |
| **YAML** | YAML Ain't Markup Language | HA / ESPHome 的配置语言 |

> 完整解释见文末 **第 15 节：术语表**。

---

## 目录

0. 术语速查（先看这里）

1. 一句话认识 Home Assistant
2. HA 的层次与安装形态
3. 核心概念
4. 安装与硬件选择
5. 第一次配置
6. 设备接入的五条主线
7. 自动化：Trigger / Condition / Action
8. Dashboard（Lovelace）
9. Add-ons 与扩展
10. 开发 Home Assistant（可选）
11. 安全与运维
12. 树莓派 3B 实战建议
13. 学习路径与项目
14. 常见问题
15. 术语表
16. 参考链接
17. 附录：autoVegetable → Home Assistant 映射

---

## 1. 一句话认识 Home Assistant

**Home Assistant（HA）是一个开源、本地优先（local-first）的家庭自动化平台。** 它把不同品牌、不同协议的设备接入同一个中枢，提供统一的状态、自动化、仪表盘和历史记录。

用我们之前的话说：

> **Home Assistant 是上位机；ESP32 / ESPHome 是下位机。**

| 项目 | 说明 |
|---|---|
| 类型 | 应用层平台（不是 OS、不是固件、不是云服务） |
| 运行位置 | 树莓派、NUC、NAS、Docker、虚拟机 |
| 主要语言 | Python（后端）+ Web（前端）+ YAML / Jinja2（配置） |
| 核心能力 | 设备接入、状态管理、自动化、仪表盘、历史、通知 |
| 治理 | Open Home Foundation 旗下项目；Nabu Casa 是主要商业合作伙伴 |
| 用户规模 | 据报道约 250 万+ 活跃用户，数千个集成 |
| 适合 | 想把多品牌设备统一管理、本地自动化、隐私优先的人 |

### HA 不是什么

- **不是操作系统**：HAOS 是官方 OS 镜像，HA Core 才是应用。
- **不是固件**：不跑在 ESP32 / UNO 上；它跑在 Linux 主机上。
- **不是云服务**：默认本地运行；HA Cloud 是可选的远程访问服务。
- **不是硬实时系统**：适合秒级自动化，不适合微秒级电机控制。
- **不是“即插即用”的成品**：需要配置、维护、更新。

---

## 2. HA 的层次与安装形态

### 2.1 层次

```mermaid
flowchart TB
    HW["硬件：树莓派 / NUC / NAS / 虚拟机"] --> OS["操作系统：HAOS / Debian / Raspberry Pi OS"]
    OS --> SUP["Supervisor + Add-ons（可选）"]
    OS --> CORE["Home Assistant Core（Python 应用）"]
    CORE --> INT["Integrations（设备接入）"]
    CORE --> AUTO["Automations / Scripts / Scenes"]
    CORE --> UI["Lovelace 前端（浏览器 / App）"]
    CORE --> DB["Recorder（SQLite / MariaDB）"]
```

### 2.2 四种安装形态

| 形态 | 是什么 | 带 Supervisor / Add-ons？ | 适合 |
|---|---|---|---|
| **HAOS**（Home Assistant OS） | 官方完整系统镜像 | ✅ | 大多数家庭用户，推荐 |
| **HA Supervised** | Debian + Supervisor | ✅ | 高级用户；官方不推荐 |
| **HA Container** | Docker 跑 HA Core | ❌ | 已有 Docker 环境、自己能管依赖 |
| **HA Core** | Python venv 直接跑 | ❌ | 开发 / 极简 |

**关键区别：**

- **Add-ons 只有 HAOS / Supervised 才有**；Container / Core 没有 Add-on 商店。
- Add-on 本质是 Supervisor 管理的 Docker 容器（Mosquitto、ESPHome、Node-RED、Zigbee2MQTT 等）。
- 如果你想要“装个 Mosquitto/ESPHome 点一下就行”，用 HAOS 最省事。

---

## 3. 核心概念

HA 的概念不多，但必须先分清：

| 概念 | 解释 | 例子 |
|---|---|---|
| **Integration（集成）** | 接入某类设备/服务的插件 | ESPHome、MQTT、ZHA、Matter、Z-Wave JS |
| **Device（设备）** | 一个物理/逻辑设备 | “菜园节点 1” |
| **Entity（实体）** | 设备的一个能力或状态 | `sensor.soil_moisture`、`switch.valve` |
| **State（状态）** | 实体当前的值 | `42`、`on`、`off`、`unavailable` |
| **Attribute（属性）** | 状态的附加信息 | 电量、信号强度、固件版本 |
| **Area（区域）** | 空间分组 | 客厅、菜园、卧室 |
| **Automation（自动化）** | 触发 → 条件 → 动作 | 土壤干 → 开阀 10 秒 |
| **Script（脚本）** | 可复用的动作序列 | “浇水”脚本 |
| **Scene（场景）** | 一组实体状态快照 | 观影模式、离家模式 |
| **Helper（辅助）** | 辅助状态/变量 | `timer`、`input_boolean`、`input_number`、`counter` |
| **Add-on（附加组件）** | HAOS 上跑的容器服务 | Mosquitto、ESPHome、Node-RED |
| **HACS / Marketplace** | 社区扩展商店 | 自定义卡片、集成 |
| **Recorder** | 历史数据库 | SQLite（默认）/ MariaDB |
| **Template（模板）** | Jinja2 动态表达式 | 动态阈值、条件 |
| **Service / Action** | 调用某个功能 | `light.turn_on`、`switch.turn_off` |
| **Event（事件）** | 事件总线上的消息 | 自动化触发、按钮点击 |

### 3.1 Entity ID 怎么读

```text
sensor.soil_moisture
  │       │
  │       └─ object_id（对象名）
  └─ domain（域/类型）
```

常见 domain：

- `sensor`：传感器数值
- `binary_sensor`：开/关、在线/离线
- `switch`：开关
- `light`：灯
- `cover`：窗帘/门
- `climate`：空调/温控
- `camera`：摄像头
- `number`：可配置数值
- `select`：下拉选项
- `button`：按钮
- `timer`：定时器

### 3.2 unique_id、device_class、state_class

- **unique_id**：集成给实体的稳定 ID。**不要随便改**，否则 HA 会当成新实体，自动化和历史会断。
- **device_class**：告诉 HA 这个实体是什么类型，比如 `moisture`、`temperature`、`illuminance`；影响图标、单位、UI。
- **state_class**：`measurement`、`total`、`total_increasing`；影响长期统计（statistics）。
- **unit_of_measurement**：单位，比如 `%`、`°C`、`lx`。

---

## 4. 安装与硬件选择

### 4.1 硬件建议

| 硬件 | 适用 | 备注 |
|---|---|---|
| **树莓派 3B（1GB）** | 轻量入门 | 64 位 HAOS；低于官方最低推荐；只适合少量集成/Add-on |
| **树莓派 4（2/4GB）** | 推荐入门 | 4GB 更稳；建议 USB SSD |
| **树莓派 5** | 更强 | 4/8GB；SSD |
| **Home Assistant Green** | 官方 appliance | 省心，适合不想折腾的人 |
| **N100 迷你主机** | 性价比/性能 | Docker / HAOS VM |
| **NAS / 虚拟机** | 已有设备 | Docker / VM |

**官方推荐最低配置：树莓派 4 + 2GB RAM（4GB 更推荐）。** 树莓派 3B 的 1GB 在最低线以下，但 64 位 HAOS 仍支持。

### 4.2 树莓派 3B 的关键事实

- **32 位 HAOS 已停止更新**（HAOS 17.0 起）；必须用 **64 位**（`rpi3_64`）。
- 1GB RAM 是硬伤：HA 更新时可能 OOM、SD 卡 swap、Supervisor 健康检查超时。
- 只适合**轻量配置**：约 15–20 个集成以内、少量 Add-on。
- 建议 **USB SSD 启动**、好电源、散热。
- **不要在 Pi 3B 上编译 ESPHome**；在笔记本/PC 编译后 OTA。
- 不要装 Studio Code Server、Frigate、Grafana/InfluxDB 这类重货。

### 4.3 安装 HAOS（高层步骤）

1. 下载 **64 位 HAOS for Raspberry Pi 3**（`rpi3_64`）。
2. 用 Raspberry Pi Imager 烧到 USB SSD / SD 卡。
3. 插网线（首次建议有线）、上电。
4. 浏览器打开：
   ```text
   http://homeassistant.local:8123
   ```
   或 `http://<树莓派IP>:8123`。
5. 完成 onboarding：账号、位置、时区、单位。
6. 安装轻量 Add-on：Mosquitto、File Editor、Samba。
7. 立刻做第一次备份。

### 4.4 访问方式

| 方式 | 说明 |
|---|---|
| 浏览器 `:8123` | 日常主入口 |
| SSH Add-on | 命令行 |
| Samba Add-on | Windows 资源管理器访问配置目录 |
| File Editor Add-on | 浏览器里改 YAML |
| Studio Code Server | 浏览器版 VS Code；Pi 3B 上很慢，不建议 |

---

## 5. 第一次配置

### 5.1 Onboarding

- 创建管理员账号；
- 设置家庭名称、位置、时区、单位；
- 是否发送匿名统计（可选）；
- 完成后进入 Overview。

### 5.2 装集成 vs 装 Add-on

| | Integration（集成） | Add-on（附加组件） |
|---|---|---|
| 是什么 | HA 内部的设备/服务接入 | HAOS 上跑的独立容器服务 |
| 在哪装 | 设置 → 设备与服务 → 添加集成 | 设置 → 附加组件 → 商店 |
| 例子 | ESPHome、MQTT、ZHA、Matter | Mosquitto、ESPHome Dashboard、Node-RED、Zigbee2MQTT |
| 是否需要 Supervisor | 否 | 是（HAOS / Supervised） |

### 5.3 推荐的第一批 Add-on

| Add-on | 作用 | Pi 3B 是否合适 |
|---|---|---|
| **Mosquitto broker** | MQTT broker | ✅ 轻量 |
| **File Editor** | 浏览器编辑 YAML | ✅ 轻量 |
| **Samba share** | 共享配置目录 | ✅ 轻量 |
| **ESPHome** | 编译/管理 ESPHome 设备 | ⚠️ 编译很重；建议在 PC 上编译 |
| **Node-RED** | 可视化流程 | ⚠️ 中等；Pi 3B 可跑但别同时开太多 |
| **Studio Code Server** | 浏览器 VS Code | ❌ Pi 3B 太重 |
| **Zigbee2MQTT** | Zigbee 网关 | ⚠️ 需要协调器；Pi 3B 可跑 |
| **Matter Server** | Matter 支持 | ⚠️ 视版本/负载 |
| **Frigate** | 视频 AI | ❌ Pi 3B 不适合 |

### 5.4 第一次备份

**设置 → 系统 → 备份 → 创建备份。** 把备份文件下载到另一台机器；不要只留在 SD 卡上。

---

## 6. 设备接入的五条主线

```mermaid
flowchart LR
    DEV["设备/传感器"] --> P1["ESPHome 原生 API"]
    DEV --> P2["MQTT"]
    DEV --> P3["Zigbee"]
    DEV --> P4["Z-Wave"]
    DEV --> P5["Matter / Thread"]
    P1 --> HA["Home Assistant"]
    P2 --> HA
    P3 --> HA
    P4 --> HA
    P5 --> HA
```

### 6.1 五种方式对比

| 方式 | HA 集成 | 需要什么 | 适合 |
|---|---|---|---|
| **ESPHome** | ESPHome | ESP32/ESP8266；原生 API（TCP 6053） | DIY 传感器/继电器，最省事 |
| **MQTT** | MQTT | Mosquitto broker；MQTT Discovery | 跨系统、第三方设备、Node-RED |
| **Zigbee** | ZHA 或 Zigbee2MQTT | Zigbee 协调器（USB 棒） | 低功耗传感器、灯 |
| **Z-Wave** | Z-Wave JS | Z-Wave USB 棒 | 门锁、温控、成熟生态 |
| **Matter / Thread** | Matter | Thread 边界路由器 | 跨品牌新品、未来生态 |
| **Wi-Fi / 云** | 厂商集成 | 厂商云/本地 API | 成品设备（插座、空调、扫地机） |

### 6.2 ESPHome 原生 API vs MQTT

| | 原生 API | MQTT |
|---|---|---|
| 端口 | TCP 6053 | 1883 / 8883 |
| 是否需要 broker | ❌ | ✅ |
| 自动发现 | mDNS + HA 集成 | MQTT Discovery |
| 加密 | Noise 加密 | TLS（可选） |
| 互操作性 | 主要给 HA | 任何 MQTT 客户端 |
| 适合 | HA 是唯一上位机 | Node-RED / 多系统共享 |

**建议：**

- 只用 HA：ESPHome 原生 API 最简单；
- 还要 Node-RED/其他系统：加 MQTT；
- 两者可以同时开，但注意 `discovery` / `discover_ip` 配置，避免两套发现打架。

### 6.3 MQTT Discovery 是什么

设备上线后向 `homeassistant/<component>/<node_id>/<object_id>/config` 发布 retained JSON，HA 自动创建设备和实体。这就是你当年“下位机自动注册 + 上报能力”的现代实现。

细节见之前的 `ARCHITECTURE.md` / `MQTT-GUIDE` 讨论。

### 6.4 Matter / Thread

- **Matter**：应用层标准，定义设备类型、数据模型、命令。
- **Thread**：网络层，基于 802.15.4 的 IPv6 mesh。
- **Thread 边界路由器**：把 Thread 网络接入家庭 LAN/IPv6，例如 HA Yellow、SkyConnect / ZBT-1 / ZBT-2、Aqara M3。
- **Multi-Admin**：一个设备可同时被 Apple Home、Google Home、Alexa、HA 管理。
- **版本**：Matter 1.4（2024）摄像头/能源，1.5（2025）扫地机，1.6（2026）继续扩展；Thread 1.4 支持跨生态凭证共享。
- **现实**：灯、插座、温控、门锁较成熟；摄像头/门铃/复杂场景仍在完善。

---

## 7. 自动化：Trigger / Condition / Action

### 7.1 模型

```text
当 [Trigger] 发生
并且 [Condition] 满足
就执行 [Action]
```

| 概念 | 作用 | 例子 |
|---|---|---|
| Trigger | 什么时候触发 | 状态变化、数值越界、时间、MQTT、Webhook |
| Condition | 额外条件 | 阀门是关的、定时器空闲、时间在白天 |
| Action | 做什么 | 开灯、开阀、延时、启动定时器、通知 |
| Mode | 多次触发怎么办 | `single`、`restart`、`queued`、`parallel` |

> HA 2024.10 之后推荐新语法：`triggers` / `conditions` / `actions`；旧的 `trigger` / `condition` / `action` 仍兼容。

### 7.2 例子 1：天黑开灯

```yaml
automation:
  - alias: "Hall light on when dark"
    triggers:
      - trigger: numeric_state
        entity_id: sensor.outdoor_illuminance
        below: 20
    conditions:
      - condition: state
        entity_id: light.hall
        state: "off"
    actions:
      - action: light.turn_on
        target:
          entity_id: light.hall
    mode: single
```

### 7.3 例子 2：复刻 autoVegetable 的灌溉逻辑

**30 分钟平均值传感器：**

```yaml
sensor:
  - platform: statistics
    name: "Soil Moisture 30min Average"
    entity_id: sensor.vegetable_soil_moisture
    state_characteristic: mean
    max_age:
      minutes: 30
```

**冷却定时器：**

```yaml
timer:
  irrigation_cooldown:
    duration: "00:30:00"
```

**自动化：**

```yaml
automation:
  - alias: "Irrigate when soil is dry"
    triggers:
      - trigger: time_pattern
        minutes: "/5"
    conditions:
      - condition: numeric_state
        entity_id: sensor.soil_moisture_30min_average
        above: 30
      - condition: state
        entity_id: switch.irrigation_valve
        state: "off"
      - condition: state
        entity_id: timer.irrigation_cooldown
        state: "idle"
    actions:
      - action: switch.turn_on
        target:
          entity_id: switch.irrigation_valve
      - delay: "00:00:10"
      - action: switch.turn_off
        target:
          entity_id: switch.irrigation_valve
      - action: timer.start
        target:
          entity_id: timer.irrigation_cooldown
        data:
          duration: "00:30:00"
    mode: single
```

> 注意：`numeric_state` 的 `for:` 是“状态持续多久”，不是“平均值”。要平均值就用 `statistics` 传感器。

### 7.4 例子 3：设备离线通知

```yaml
automation:
  - alias: "Vegetable node offline alert"
    triggers:
      - trigger: state
        entity_id: binary_sensor.vegetable_node_status
        to: "off"
        for: "00:05:00"
    actions:
      - action: notify.mobile_app_phone
        data:
          message: "Vegetable node has been offline for 5 minutes."
```

> 实际实体名取决于你的集成；ESPHome 设备通常有 `status` 或 `online` 实体。

### 7.5 Template 条件

```yaml
condition: template
value_template: "{{ states('sensor.soil_moisture') | float(0) > 30 }}"
```

常用模板：

```jinja2
{{ states('sensor.temperature') | float(0) > 25 }}
{{ is_state('switch.valve', 'on') }}
{{ now().hour >= 18 }}
{{ states('sensor.battery') | int(0) < 20 }}
```

### 7.6 Helper（辅助）

| Helper | 用途 |
|---|---|
| `timer` | 冷却/延时/倒计时 |
| `input_boolean` | 开关状态/模式标志 |
| `input_number` | 阈值/参数 |
| `input_select` | 模式选择 |
| `counter` | 计数 |
| `schedule` | 时间段 |

### 7.7 调试自动化

- 自动化详情页 → **Traces**：看每次触发的条件/动作；
- **Logbook**：看实体状态变化；
- **开发者工具 → 状态/服务/模板**：手动测试；
- 自动化 `mode` 和 `max_exceeded`：避免重复触发。

---

## 8. Dashboard（Lovelace）

Lovelace 是 HA 的仪表盘系统：

- **View**：一个页面/标签；
- **Card**：页面上的卡片（实体、图表、按钮、摄像头）；
- **Theme**：主题；
- **Mobile App**：手机端。

### 8.1 常用卡片

```yaml
type: entities
title: 菜园
entities:
  - sensor.soil_moisture_30min_average
  - sensor.air_temperature
  - switch.irrigation_valve
  - timer.irrigation_cooldown
```

```yaml
type: history-graph
title: 土壤湿度
hours_to_show: 24
entities:
  - entity: sensor.soil_moisture
```

### 8.2 自定义卡片

通过 HACS / Marketplace 安装：

- Mushroom：简洁的实体卡片；
- Mini Graph Card：曲线；
- Button Card：自定义按钮；
- ApexCharts：复杂图表。

> Pi 3B 上不要堆太多复杂卡片，浏览器会卡。

---

## 9. Add-ons 与扩展

### 9.1 常用 Add-on

| Add-on | 作用 | Pi 3B |
|---|---|---|
| Mosquitto broker | MQTT broker | ✅ |
| File Editor | 编辑 YAML | ✅ |
| Samba share | 共享配置目录 | ✅ |
| ESPHome | 编译/管理 ESPHome | ⚠️ 编译重，建议 PC |
| Node-RED | 可视化流程 | ⚠️ 中等 |
| Zigbee2MQTT | Zigbee 网关 | ⚠️ 需要协调器 |
| Matter Server | Matter 支持 | ⚠️ 视负载 |
| Z-Wave JS | Z-Wave 支持 | ⚠️ 需要 USB 棒 |
| MariaDB | 数据库 | ⚠️ 中等 |
| InfluxDB + Grafana | 长期数据/图表 | ❌ Pi 3B 偏重 |
| Frigate | 视频 AI | ❌ 不适合 |
| Studio Code Server | 浏览器 VS Code | ❌ 太重 |

### 9.2 HACS / Marketplace

- HACS 是社区扩展商店：自定义集成、卡片、主题；
- 2026 年 HA 正在把 HACS 能力向 **Marketplace** 过渡（据报道 2026.11 起）；
- 装之前看兼容版本和维护状态。

### 9.3 Node-RED 是什么关系

- Node-RED 是**通用事件流引擎**，不是 HA 的一部分；
- 可以作为 HA Add-on 安装；
- 适合复杂流程、协议转换、可视化编排；
- 简单自动化用 HA 自带即可，不必上 Node-RED。

---

## 10. 开发 Home Assistant（可选）

### 10.1 三个层次

| 层次 | 你要做的事 | 工具 |
|---|---|---|
| **使用** | 加设备、写自动化、做仪表盘 | 浏览器 |
| **配置** | 改 YAML、模板、脚本 | File Editor / Studio Code Server / Samba / SSH / VS Code |
| **开发** | 写自定义集成、改 HA Core | Python + VS Code Dev Containers + pytest |

### 10.2 配置 HA

- `configuration.yaml`：主配置；
- `automations.yaml`：自动化；
- `scripts.yaml`：脚本；
- `scenes.yaml`：场景；
- `secrets.yaml`：密钥；
- `.storage/`：HA 自动生成的注册表（不要手改）。

编辑方式：

- **File Editor**：轻量；
- **Samba**：Windows 资源管理器直接编辑；
- **SSH**：命令行；
- **Studio Code Server**：浏览器 VS Code（Pi 3B 太重）。

### 10.3 开发 HA 集成

- 语言：Python（官方手动环境要求 Python 3.14+，以文档为准）；
- 工具：**VS Code + Dev Containers + Docker + pytest**；
- 流程：fork `home-assistant/core` → clone → VS Code “Reopen in Container” → `script/setup` → F5 调试；
- 没有“HA 专用 IDE”；VS Code 是事实标准。

> Dev Container 很吃资源，**不要在 Pi 3B 上跑**；在 Windows/Linux PC 上开发。

### 10.4 开发 ESPHome 设备

- ESPHome YAML；
- ESPHome Dashboard / CLI；
- 编译在 PC，OTA 到设备；
- 不要把 ESPHome 编译放在 Pi 3B 上。

---

## 11. 安全与运维

### 11.1 安全

- **本地优先**：能本地控制就不依赖厂商云。
- **不要端口转发**：不要把 SSH(22)、HA(8123) 直接暴露到公网。
- **远程访问**：Tailscale / WireGuard / HA Cloud。
- **2FA + 强密码**：HA 用户、SSH、MQTT。
- **网络隔离**：IoT 设备放独立 VLAN/SSID。
- **最小权限**：MQTT ACL、Samba 只读共享、SSH 密钥登录。

### 11.2 备份

- 设置 → 系统 → 备份；
- 备份包含配置、Add-on 数据、数据库；
- **下载到另一台机器**，不要只留在 SD 卡；
- 定期测试恢复。

### 11.3 更新

- HA 每月发布新版本；
- 更新前看 release notes / breaking changes；
- 先备份；
- Add-on 也要更新；
- 不要长期停在过旧版本（集成兼容性会变）。

### 11.4 硬件维护

- 用 SSD，少用 SD 卡；
- 好电源；
- 散热；
- 监控 CPU/RAM/存储；
- 日志和数据库会增长，定期清理/迁移。

---

## 12. 树莓派 3B 实战建议

### 12.1 能做什么

- 学习 HA 基本概念；
- 接几个 ESPHome 设备；
- 跑 Mosquitto + File Editor + Samba；
- 做少量自动化 + 简单仪表盘。

### 12.2 不要做什么

- 不要用 32 位 HAOS（已停更）；
- 不要装 Studio Code Server、Frigate、Grafana/InfluxDB；
- 不要在 Pi 3B 上编译 ESPHome；
- 不要同时跑太多 Add-on；
- 不要指望它做视频 AI/长期数据库。

### 12.3 优化清单

1. **64 位 HAOS**（`rpi3_64`）；
2. **USB SSD 启动**；
3. 官方 5V/2.5A 电源；
4. 散热片/小风扇；
5. 只装轻量 Add-on；
6. 关闭不用的集成；
7. 定期备份；
8. 如果 OOM：减少 Add-on，或迁移到 Pi 4/5、HA Green、N100。

### 12.4 替代方案

- Pi 3B 当 **MQTT/ESPHome 边缘节点**；
- HA 跑在 Pi 4/5、HA Green、N100 迷你主机、NAS/VM 上。

---

## 13. 学习路径与项目

### 13.1 四周入门

| 周 | 目标 | 项目 |
|---|---|---|
| 第 1 周 | 装好 HA，接一个 ESPHome 设备 | ESP32 + 温湿度传感器 |
| 第 2 周 | 自动化、Helper、脚本 | 温度过高开风扇 |
| 第 3 周 | MQTT / Node-RED | 传感器 → Mosquitto → Node-RED 流程 |
| 第 4 周 | Zigbee / Matter / Thread | 接一个 Zigbee 传感器或 Matter 灯 |

### 13.2 项目 ideas

- **菜园自动灌溉**：土壤湿度 + 阀门 + timer（复刻 autoVegetable）；
- **房间气候**：温度/湿度 + 空调/风扇/加湿器；
- **存在感应灯**：PIR/毫米波 + 灯；
- **能耗监测**：智能插座 + 统计；
- **摄像头通知**：摄像头 + 人形检测 + 手机通知；
- **语音控制**：ESP32-S3 + ESP-SR + HA；
- **离线自动化**：ESPHome 本地逻辑 + HA 兜底。

---

## 14. 常见问题

**Q1：HA、HAOS、HA Core、Supervisor 到底什么关系？**
HA 是应用；HAOS 是官方 OS 镜像；Supervisor 是 HAOS 里的管理器；Core 是 Python 应用本体。

**Q2：HA 和 ESPHome 什么关系？**
ESPHome 是设备固件框架，HA 是上位机；两者通过原生 API 或 MQTT 通信。

**Q3：HA 和 MQTT 什么关系？**
MQTT 是消息协议；HA 通过 MQTT 集成订阅/发布；ESPHome 可以不用 MQTT，直接用原生 API。

**Q4：HA 和 Node-RED 什么关系？**
Node-RED 是通用流程引擎，可作为 HA Add-on；简单自动化用 HA 自带即可。

**Q5：树莓派 3B 够用吗？**
能跑，但 1GB RAM 是硬伤；只适合轻量入门；长期建议 Pi 4/5、HA Green、N100。

**Q6：HA 必须联网吗？**
不必须。核心自动化可本地运行；部分集成/云服务需要网络。

**Q7：必须用 MQTT 吗？**
不必须。ESPHome 原生 API 不需要 broker；MQTT 用于互操作/多系统。

**Q8：HA 能跑在 UNO/ESP32 上吗？**
不能。HA 是上位机，跑在 Linux 主机；UNO/ESP32 是下位机。

**Q9：实体为什么显示 unavailable？**
设备离线、网络问题、集成断连、availability topic 没更新。

**Q10：YAML 在哪改？**
File Editor、Samba、SSH、Studio Code Server；`.storage/` 不要手改。

**Q11：怎么远程访问？**
Tailscale/WireGuard/HA Cloud；不要端口转发。

**Q12：Add-on 商店为什么没有？**
你用的是 Container/Core，不是 HAOS/Supervised。

**Q13：实体 ID 怎么变了？**
`unique_id` 变了，或集成重新注册；自动化和历史会断。

**Q14：HACS 和 Marketplace 什么关系？**
HACS 是社区商店；2026 年 HA 在向 Marketplace 过渡。

---

## 15. 术语表

| 术语 | 含义 |
|---|---|
| HA | Home Assistant |
| HAOS | Home Assistant OS |
| Supervisor | HAOS 里的服务/Add-on 管理器 |
| Core | Home Assistant 应用本体（Python） |
| Integration | 设备/服务集成 |
| Device | 设备 |
| Entity | 实体（设备的一个能力/状态） |
| Entity ID | `domain.object_id`，如 `sensor.temperature` |
| unique_id | 集成给实体的稳定 ID |
| device_class | 实体语义类型（温度、湿度、光照等） |
| state_class | 统计类型（measurement/total 等） |
| Area | 区域 |
| Automation | 自动化 |
| Script | 脚本 |
| Scene | 场景 |
| Helper | 辅助状态/变量 |
| Add-on | HAOS 上的容器服务 |
| HACS | 社区扩展商店 |
| Lovelace | 仪表盘系统 |
| Recorder | 历史数据库 |
| Template | Jinja2 模板 |
| Service/Action | 调用功能 |
| Event | 事件 |
| Matter | 跨品牌智能家居应用层标准 |
| Thread | 基于 802.15.4 的 IPv6 mesh |
| Zigbee | 低功耗 mesh 协议 |
| Z-Wave | 低功耗 mesh 协议 |
| MQTT | 发布/订阅消息协议 |
| ESPHome | ESP32/ESP8266 固件框架 |
| Supervisor | Add-on 管理器 |
| Nabu Casa | HA 背后的商业公司 |
| Open Home Foundation | HA/ESPHome 等项目的基金会 |

---

## 16. 参考链接

### 官方

- [Home Assistant 官网](https://www.home-assistant.io/)
- [Home Assistant 文档](https://www.home-assistant.io/docs/)
- [Home Assistant OS 文档](https://www.home-assistant.io/installation/)
- [Home Assistant 支持的板子](https://contributors.home-assistant.io/os/operating-system/boards/)
- [Home Assistant 开发环境](https://contributors.home-assistant.io/core/development/environment/)
- [Home Assistant MQTT 集成](https://www.home-assistant.io/integrations/mqtt/)
- [Home Assistant ESPHome 集成](https://www.home-assistant.io/integrations/esphome/)
- [Home Assistant Matter 集成](https://www.home-assistant.io/integrations/matter/)

### ESPHome / MQTT

- [ESPHome 官网](https://esphome.io/)
- [ESPHome Native API](https://esphome.io/components/api/)
- [ESPHome MQTT](https://esphome.io/components/mqtt/)
- [Mosquitto](https://mosquitto.org/)

### 治理 / 社区

- [Open Home Foundation](https://www.openhomefoundation.org/)
- [Open Home Foundation 成立公告](https://www.openhomefoundation.org/blog/announcing-the-open-home-foundation/)
- [Home Assistant 社区](https://community.home-assistant.io/)

### 树莓派 3B

- [社区讨论：Raspberry Pi 3 安装](https://community.home-assistant.io/t/raspberry-pi-3-installation/1021005)
- [HAOS 17.0 发布说明（32 位终止）](https://newreleases.io/project/github/home-assistant/operating-system/release/17.0)
- [2026 Pi 3 实测与限制](https://electricalflux.com/mcu-raspberry/home-assistant-raspberry-pi-3b-limits-fixes)

---

## 17. 附录：autoVegetable → Home Assistant 映射

| 旧项目 | HA 对应 |
|---|---|
| `clientUno2.ino` + `equipInterface` | ESPHome YAML（sensor/switch） |
| `boardDefine.json` / `equipTypeDefine.json` | ESPHome 实体 + HA 自动发现 |
| `autovegetableServer.js` 规则引擎 | HA Automation |
| `ruleTableReal.json` | HA automation YAML |
| `collectFileSave.json` + D3 | HA Recorder + Lovelace / Grafana |
| `fakeClient.js` | ESPHome 开发工具 / HA Developer Tools |
| Web 复选框 | HA Dashboard |
| `recordCrimeScene()` | HA Logbook / History / Traces |
| 自定义 UDP 协议 | ESPHome 原生 API / MQTT |
| `TOPConfigure.json` | HA 设备注册表 |
| EEPROM board ID | `device.identifiers` / `unique_id` |

---

> 本文是入门与实战指南，不是官方文档替代品。版本、硬件支持、价格会变化；动手前请以官方文档为准。
