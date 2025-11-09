管理员账号：admin
管理员密码：admin123

## 🆕 最新功能更新 (2025-11-09)

### 联程航班舱位自动降级功能
当预订联程航班时，如果某段航班的飞机没有您选择的舱位，系统会：
- ✅ 自动检测舱位配置
- ✅ 智能降级到最接近的可用舱位
- ✅ 明确显示降级信息
- ✅ 让您确认后再完成预订
- ✅ 按实际舱位公平定价

**详细说明**: 查看 [舱位降级快速指南](update_reports/CABIN_DOWNGRADE_QUICK_GUIDE.md)

---

## 数据管理说明

### CSV数据文件管理
所有航空公司数据（飞机型号、航班、机组成员）使用CSV文件存储，方便编辑和维护：

**数据文件位置**: `data/` 目录
- `data/aircrafts.csv` - 飞机型号配置
- `data/flights.csv` - 航班信息
- `data/crew.csv` - 机组成员信息

### 如何添加/修改数据

#### 1. 添加新飞机型号
编辑 `data/aircrafts.csv` 文件，添加新行：
```csv
type,firstClassRows,businessClassRows,premiumEconomyRows,economyClassRows,seatsPerRow
B787-9,8,28,20,48,9
```

**字段说明：**
- type: 飞机型号（如 B787-9）
- firstClassRows: 头等舱行数
- businessClassRows: 商务舱行数
- premiumEconomyRows: 超级经济舱行数
- economyClassRows: 经济舱行数
- seatsPerRow: 每行座位数

#### 2. 添加新航班
编辑 `data/flights.csv` 文件，添加新行：
```csv
flightNumber,origin,destination,departureTime,arrivalTime,aircraftType
CA989,PEK,LAX,15:30,11:00,B787-9
```

**字段说明：**
- flightNumber: 航班号（如 CA989）
- origin: 出发地IATA代码（如 PEK）
- destination: 目的地IATA代码（如 LAX）
- departureTime: 起飞时间（如 15:30）
- arrivalTime: 到达时间（如 11:00 或 11:00+1表示跨天）
- aircraftType: 飞机型号（必须在aircrafts.csv中存在）

#### 3. 添加机组成员
编辑 `data/crew.csv` 文件，添加新行：
```csv
id,name,role,qualifications
P001,Captain Zhang Wei,PILOT,"B787-9,B787-8,B787-10,B777-300ER"
CC001,Flight Attendant Li Na,CABIN_CREW,"A380-800,A350-900,B787-9"
```

**字段说明：**
- id: 员工ID（P开头=飞行员，CC开头=乘务员）
- name: 姓名
- role: 角色（PILOT 或 CABIN_CREW）
- qualifications: 资质列表（多个用逗号分隔，需用引号包围）

### CSV文件优势
- ✅ 简单直观，纯文本格式
- ✅ 可用Excel、记事本等工具编辑
- ✅ 不需要重新编译程序即可修改数据
- ✅ 易于版本控制和备份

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
