# 航空数据管理快速指南
# Quick Guide for Airline Data Management

**⚠️ 重要提示**: 所有航空数据现在集中在一个独立文件中管理！

---

## 📁 数据文件位置

**主数据文件**: `src/AirlineData.cpp`

这是唯一需要编辑航空数据的文件！包含：
- ✈️ 所有飞机型号
- 🛫 所有航班信息
- 👨‍✈️ 所有机组成员

---

## 🔧 如何添加/修改数据

### 1️⃣ 添加新飞机型号

**文件**: `src/AirlineData.cpp`  
**函数**: `initializeAircrafts()`

```cpp
aircrafts.push_back(new Aircraft(
    "B787-9",     // 机型名称
    8,            // 头等舱行数
    32,           // 商务舱行数  
    8,            // 超级经济舱行数 ⭐新增
    28,           // 经济舱行数
    9             // 每行座位数
));
// 这将是下一个索引,如索引26
```

**重要**: 记住飞机在数组中的索引（从0开始），添加航班时需要用到！

---

### 2️⃣ 添加新航班

**文件**: `src/AirlineData.cpp`  
**函数**: `initializeFlights()`

```cpp
flights.push_back(new Flight(
    "CA989",        // 航班号 (航空公司代码+数字)
    "PEK",          // 出发地IATA代码
    "LAX",          // 到达地IATA代码
    "15:30",        // 起飞时间 (HH:MM)
    "11:00",        // 到达时间 (HH:MM 或 HH:MM+1跨天)
    aircrafts[24]   // 飞机索引 ⭐对应上面的飞机
));
```

**常用航空公司代码**:
- CA = 中国国际航空
- MU = 中国东方航空
- CZ = 中国南方航空
- BA = 英国航空
- AF = 法国航空
- EK = 阿联酋航空
- UA = 美联航
- AA = 美国航空

---

### 3️⃣ 添加机组成员

**文件**: `src/AirlineData.cpp`  
**函数**: `initializeCrewMembers()`

#### 飞行员（需要机型资质）:
```cpp
Crew* pilot = new Crew("P007", "Captain Name", CrewRole::PILOT);
pilot->addQualification("B787-9");
pilot->addQualification("B777-300ER");
crewMembers.push_back(pilot);
```

#### 乘务员（无需机型资质）:
```cpp
crewMembers.push_back(new Crew(
    "C111",                  // 员工ID
    "FA Jessica Wang",       // 姓名
    CrewRole::CABIN_CREW    // 角色
));
```

---

## 🪑 座位图显示说明

系统现在使用数字显示座位类型：

| 数字 | 含义 | 说明 |
|-----|------|------|
| **4** | 头等舱 | First Class |
| **3** | 商务舱 | Business Class |
| **2** | 超级经济舱 | Premium Economy ⭐新增 |
| **1** | 经济舱 | Economy Class |
| **0** | 已被占用 | Occupied/Booked |

**示例座位图**:
```
   A B C D E F
 1 4 4 4 4 4 4   <- 头等舱
 2 3 3 3 3 3 3   <- 商务舱
 3 3 0 3 3 3 3   <- 商务舱 (B座已被占用)
 4 2 2 2 2 2 2   <- 超级经济舱
 5 1 1 1 1 1 1   <- 经济舱
```

---

## 🗂️ 当前飞机索引参考

### 空客系列 (Airbus)
```cpp
[0]  A319-100
[1]  A320-200
[2]  A320neo
[3]  A321-200
[4]  A321neo
[5]  A321LR
[6]  A321XLR
[7]  A330-200
[8]  A330-300
[9]  A330-900neo
[10] A350-900
[11] A350-1000
[12] A380-800
```

### 波音系列 (Boeing)
```cpp
[13] B737-700
[14] B737-800
[15] B737-900ER
[16] B737 MAX 8
[17] B737 MAX 9
[18] B747-400
[19] B747-8
[20] B767-300ER
[21] B777-200ER
[22] B777-300ER
[23] B787-8
[24] B787-9
[25] B787-10
```

---

## 🛠️ 编译和运行

### 方法1: 命令行
```bash
g++ -g src/*.cpp -I include -o airline_reservation.exe
./airline_reservation.exe
```

### 方法2: VS Code
按 `Ctrl+Shift+B` 或选择 `Terminal > Run Build Task`

---

## ✅ 修改检查清单

每次修改数据后，请检查：
- [ ] 在 `src/AirlineData.cpp` 中修改了数据
- [ ] 飞机索引使用正确
- [ ] 机场代码为3字母IATA代码（大写）
- [ ] 航班号格式正确
- [ ] 时间格式为 "HH:MM"
- [ ] 跨天航班使用 "+1" 标记
- [ ] 机型参数包含5个值（新增超级经济舱）
- [ ] 编译成功无错误

---

## 📝 示例：添加完整航线

假设我们要添加从上海到洛杉矶的航班：

```cpp
// 1. 选择或添加飞机（已存在B787-9，索引24）

// 2. 在 initializeFlights() 中添加
flights.push_back(new Flight(
    "MU577",        // 东航577
    "PVG",          // 上海浦东
    "LAX",          // 洛杉矶
    "16:30",        // 下午4:30起飞
    "12:00",        // 中午12点到达（当天）
    aircrafts[24]   // B787-9
));

// 3. 重新编译运行即可！
```

---

## 🔍 常见机场IATA代码

| 代码 | 城市 |
|-----|------|
| PEK | 北京首都 |
| PVG | 上海浦东 |
| HKG | 香港 |
| HND | 东京羽田 |
| ICN | 首尔仁川 |
| SIN | 新加坡 |
| LAX | 洛杉矶 |
| SFO | 旧金山 |
| JFK | 纽约肯尼迪 |
| LHR | 伦敦希思罗 |
| CDG | 巴黎戴高乐 |
| FRA | 法兰克福 |
| DXB | 迪拜 |
| SYD | 悉尼 |

完整列表请参考 `AIRPORT_DATABASE.md`

---

## 💡 提示

1. **不要直接修改** `AirlineReservationSystem.cpp` 中的 `initializeData()` 函数
2. **所有数据** 都在 `AirlineData.cpp` 中管理
3. **添加飞机后** 记得更新索引
4. **测试新航班** 前先编译确保无错误

---

**祝您使用愉快！** ✈️

*最后更新: 2025年11月7日*
