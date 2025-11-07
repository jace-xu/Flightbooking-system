管理员账号：admin
管理员密码：admin123

## 数据管理说明

### 航空数据集中管理
所有航空公司数据（飞机型号、航班、机组成员）现在集中在独立文件中管理：

**数据文件位置**: `src/AirlineData.cpp`

这个文件包含三个主要函数：
1. `initializeAircrafts()` - 管理所有飞机型号
2. `initializeFlights()` - 管理所有航班信息  
3. `initializeCrewMembers()` - 管理所有机组成员

### 如何添加/修改数据

#### 1. 添加新飞机型号
编辑 `src/AirlineData.cpp` 中的 `initializeAircrafts()` 函数：
```cpp
aircrafts.push_back(new Aircraft(
    "机型名称",        // 如 "B787-9"
    头等舱行数,       // 如 8
    商务舱行数,       // 如 32
    超级经济舱行数,   // 如 8
    经济舱行数,       // 如 28
    每行座位数        // 如 9
));
```

#### 2. 添加新航班
编辑 `src/AirlineData.cpp` 中的 `initializeFlights()` 函数：
```cpp
flights.push_back(new Flight(
    "航班号",         // 如 "CA989"
    "出发地IATA",    // 如 "PEK"
    "到达地IATA",    // 如 "LAX"
    "起飞时间",       // 如 "15:30"
    "到达时间",       // 如 "11:00" 或 "11:00+1"(跨天)
    aircrafts[索引]   // 飞机索引
));
```

#### 3. 添加机组成员
编辑 `src/AirlineData.cpp` 中的 `initializeCrewMembers()` 函数。

### 座位图说明
- **4** = 头等舱 (First Class)
- **3** = 商务舱 (Business Class)
- **2** = 超级经济舱 (Premium Economy)
- **1** = 经济舱 (Economy Class)
- **0** = 已被选择 (Occupied)

### 编译和运行
```bash
g++ -g src/*.cpp -I include -o airline_reservation.exe
./airline_reservation.exe
```

或使用VS Code任务: `Ctrl+Shift+B`
