# 智慧教室设备管理与集中控制平台（SmartClassroom）

本项目是《Qt 应用程序开发》课程设计。目标是在 Windows 上开发一个简体中文桌面应用，集中查看教室设备状态、下发控制命令并记录运行情况。设备侧计划采用独立软件模拟器，便于在没有 ESP32 等硬件的情况下完成联调和演示。

## 当前进度

- **已完成**：开发环境检查、qmake 工程和项目目录初始化、Qt Widgets 主窗口和侧边导航框架、本地 Git 仓库与项目文档。
- **计划实现**：页面切换与设备总览、教室和设备管理、设备接入与集中控制、场景联动、定时控制、告警和运行记录。当前窗口显示总览占位和「通信未启动」状态。

## 技术栈与开发环境

| 用途 | 技术与版本 |
| --- | --- |
| 操作系统与语言 | Windows，C++17 |
| IDE 与工具链 | Qt Creator 20.0.1，Qt 6.10.3 MinGW 64-bit，GCC/G++ 13.1.0 x64 |
| 构建 | qmake 和 mingw32-make。主工程入口为 SmartClassroom.pro |
| 界面 | Qt Core、Qt GUI、Qt Widgets，简体中文，计划使用 Model/View 展示数据 |
| 设备通信 | Qt Network，计划使用 TCP 和 JSON |
| 数据存储 | Qt SQL 与 QSQLITE 驱动，计划使用 SQLite |
| 定时任务与版本管理 | 计划使用 QTimer，使用 Git 管理版本 |

## 目录结构

~~~text
SmartClassroom/
├── SmartClassroom.pro       主工程入口
├── src/
│   ├── main.cpp             程序入口
│   ├── ui/                  主窗口及 Qt Designer 表单
│   ├── models/              数据模型
│   ├── network/             网络通信
│   ├── services/            业务逻辑
│   ├── database/            数据库管理
│   └── utils/               公共工具
├── resources/               图标和样式等资源
├── simulator/               独立设备模拟器
├── tests/                   测试代码与数据
└── docs/                    环境检查及各阶段开发记录
~~~

模型、通信、业务、数据库及模拟器等目录为后续阶段预留。空目录由 Git 克隆后可按需创建。运行期数据库和日志可分别置于运行目录的 data 与 logs 子目录，或置于项目根目录的 runtime 子目录。

## 在 Qt Creator 中构建运行

1. 选择「文件 → 打开文件或项目」，打开项目根目录中的 [SmartClassroom.pro](SmartClassroom.pro)。
2. 配置 **Desktop Qt 6.10.3 MinGW 64-bit** Kit，选择 **Debug**。将构建目录设在源码目录之外。本机使用 **F:\Codex\huancun\SmartClassroom\build-qmake-qtcreator**；其他机器可使用自己的外部构建路径。
3. 点击「Configure Project」，按 **Ctrl+B** 编译，再按 **Ctrl+R** 运行。程序启动后显示侧边导航和总览占位，点击右上角关闭按钮即可退出。

## 软件模拟设备方案

计划在 simulator 目录下开发独立进程，模拟灯光、风扇或投影仪等设备。模拟器通过 TCP 连接平台，以 JSON 上报标识和状态，并接收控制指令、返回执行结果。通过该方案可复现设备在线、离线、状态变化和模拟告警等场景。

## 开发计划

| 阶段 | 主要内容 |
| --- | --- |
| 工程准备 | 环境核验、基础窗口、工程结构、Git 与 README |
| 基础管理 | 导航和总览、教室与设备数据模型、SQLite 持久化 |
| 设备联调 | 定义 TCP/JSON 消息、实现通信和独立模拟器、验证状态上报与命令 |
| 集中控制与验收 | 场景联动、定时控制、告警与运行记录、联调测试和演示 |

## Git 开发规范

主分支为 main。每个提交对应一次实际功能新增、缺陷修复、代码优化、测试变更或重要文档更新。提交前检查差异和暂存清单，按变更范围完成验证。提交说明采用「类型: 简述」格式，提交历史应反映实际开发过程。

| 类型 | 用途 |
| --- | --- |
| feat | 新增功能 |
| fix | 修复问题 |
| refactor | 重构代码 |
| docs | 更新文档 |
| test | 新增或调整测试 |
| style | 优化界面或代码格式 |
| chore | 工程配置与维护 |
