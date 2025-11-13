# 航空订票系统 (Airline Reservation System)

## 系统简介

这是一个功能完整的航空订票管理系统，支持乘客订票、支付、值机以及管理员的航班管理功能。

## 快速开始

### 编译（VS Code 任务，生成带图标的 FlightTicketSystem.exe）
1. 打开项目文件夹
2. 按 `Ctrl+Shift+B` 运行默认构建任务（自动 windres 编译 `res/app.rc` → 链接生成 `FlightTicketSystem.exe`，嵌入 `test/icon.ico` 图标，静态链接）

### 运行程序
1. 双击 `FlightTicketSystem.exe`（或运行 VS Code 任务：`run FlightTicketSystem`）
2. 在启动选择界面选择模式：
   - 输入 `1` - 乘客系统（图形界面）
   - 输入 `2` - 管理员系统（命令行）
   - 输入 `0` - 退出

提示：运行时需保证 `data/` 目录与可执行文件同级（CSV 数据依赖）。

### 示例查询
- 既有直飞也有联程的示例数据已包含在 `data/flights.csv`。
- 可试：`PEK → LAX`，日期如 `2025-11-15`（示例可能包含 `PEK→PVG→LAX` 联程）。

## 管理员账号

- 用户名：`admin`
- 密码：`admin123`

## 系统功能

### 乘客系统 (GUI)
- 注册/登录
- 搜索航班（支持直飞和转机；首段按所选日期匹配，后续段自动按衔接推断日期）
- 预订机票
- 在线支付
- 办理值机选座
- 查看订单
- 取消订单
- 查看个人信息和会员权益

### 管理员系统 (控制台)
- 管理飞机型号
- 管理航班信息
- 管理机组成员
- 查看乘客列表
- 查看航班状态
- 生成飞行计划
- 生成飞行简报
- 自动调度航班
- 管理候补队列

## 数据文件

所有数据保存在 `data` 文件夹中，包括：
- `aircrafts.csv` - 飞机型号配置
- `airports.csv` - 机场信息
- `crew.csv` - 机组成员
- `flights.csv` - 航班信息
- `passengers.csv` - 乘客数据
- `orders.csv` - 订单记录
- `reservations.csv` - 预订信息
- `waitlist.csv` - 候补名单

## 项目结构

```
Filghtbooking_v6/
├── include/              # 头文件
│   ├── Aircraft.h
│   ├── AirlineData.h
│   ├── AirlineReservationSystem.h
│   ├── Airport.h
│   ├── Crew.h
│   ├── DataLoader.h
│   ├── Flight.h
│   ├── FlightCalculator.h
│   ├── FlightPlan.h
│   ├── Order.h
│   ├── OrderManager.h
│   ├── Passenger.h
│   ├── PassengerUI.h     # GUI界面
│   ├── Reservation.h
│   ├── Seat.h
│   └── Utils.h
├── src/                  # 源文件
│   ├── *.cpp             # 对应的实现文件
│   └── main.cpp          # 主程序入口
├── data/                 # 数据文件
│   └── *.csv
├── update_reports/       # 更新说明文档
│   ├── GUI_UPDATE.md
│   └── GUI_TEST_GUIDE.md
├── res/                  # 资源（应用图标等），`app.rc` 会被编译为 app.o 链接入 EXE
├── scripts/
│   └── make_release.ps1  # 打包脚本：生成 dist/ 与 release/*.zip
├── .vscode/
│   └── tasks.json        # VS Code 任务（构建/运行/打包）
├── dist/                 # 打包产物目录（脚本生成）
├── release/              # 最终压缩包（脚本生成）
└── README.md            # 本文件
```

## 技术特性

- **数据结构：** 使用哈希表、二叉搜索树、优先队列、图等数据结构
- **算法：** Dijkstra最短路径算法用于转机航班搜索
- **GUI：** Win32 API 原生 Windows 界面
- **数据持久化：** CSV文件存储
- **静态链接：** 生成尽量独立的可执行文件（仍需携带 data/ 目录）

## 打包

有两种方式打包为 Zip：

- VS Code 任务：在命令面板执行 `package FlightTicketSystem.zip`
- 直接 PowerShell（项目根目录）：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\make_release.ps1
```

可自定义压缩包名（示例去空格）：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\make_release.ps1 -OutName "FlightTicketSystem"
```

产物：`release/<OutName>.zip`，包含 `FlightTicketSystem.exe`、`data/`、源码、资源与 VS Code 配置。

### 手动编译（备选，PowerShell）
如无需资源文件，可快速编译简化版：

```powershell
"C:/WinLibs/mingw64/bin/g++.exe" -g -std=c++17 ^
 src/Aircraft.cpp src/AirlineData.cpp src/AirlineReservationSystem.cpp src/Airport.cpp src/Crew.cpp src/DataLoader.cpp ^
 src/Flight.cpp src/FlightCalculator.cpp src/FlightPlan.cpp src/Order.cpp src/OrderManager.cpp src/Passenger.cpp ^
 src/PassengerUI.cpp src/Reservation.cpp src/Seat.cpp src/main.cpp -I include -o airline_reservation.exe ^
 -mwindows -static -static-libgcc -static-libstdc++ -lwinpthread -lcomctl32 -lgdi32 -luser32
```

## 常见问题

- 运行空白/找不到数据：请确认 `data/` 目录与 EXE 在同级目录。
- IntelliSense 报头文件不一致：如果你看到“找不到成员/未定义标识符”等，而编译正常，
   可能是 `dist/include` 的旧头文件与 `include` 冲突。把 VS Code 的 includePath 调整为优先 `include/`，或同步更新 `dist/include`。

## 系统要求

- Windows 7 或更高版本
- MinGW-w64 (包含g++编译器)

## 开发环境

- Visual Studio Code
- C++11 或更高版本
- MinGW-w64 GCC

---

**版本：** v3.1 (GUI Polish & Connecting Flights)  
**最后更新：** 2025-11-12
