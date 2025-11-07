# 数据管理指南 - JSON配置方式

## 📁 数据文件结构

```
project/
├── data/                      # 数据文件夹
│   ├── aircrafts.json        # 飞机型号配置
│   ├── flights.json          # 航班信息配置
│   ├── crew.json             # 机组成员配置
│   └── airports.json         # 机场信息(预留)
├── airline_reservation.exe   # 可执行文件
└── ...
```

## 🎯 优势

✅ **数据与代码分离** - 无需重新编译即可修改数据  
✅ **易于管理** - JSON格式直观,易于编辑  
✅ **便于扩展** - 轻松添加新飞机、航班、机组成员  
✅ **灵活部署** - data文件夹和exe文件放在同一目录即可  
✅ **备份简单** - 只需备份data文件夹  

---

## 📝 数据文件说明

### 1. aircrafts.json - 飞机型号配置

```json
{
  "aircrafts": [
    {
      "type": "A320-200",
      "firstClassRows": 0,
      "businessClassRows": 12,
      "premiumEconomyRows": 0,
      "economyClassRows": 24,
      "seatsPerRow": 6
    }
  ]
}
```

**字段说明:**
- `type`: 飞机型号名称
- `firstClassRows`: 头等舱行数
- `businessClassRows`: 商务舱行数
- `premiumEconomyRows`: 超级经济舱行数
- `economyClassRows`: 经济舱行数
- `seatsPerRow`: 每行座位数

---

### 2. flights.json - 航班配置

```json
{
  "flights": [
    {
      "flightNumber": "CA989",
      "origin": "PEK",
      "destination": "LAX",
      "departureTime": "15:30",
      "arrivalTime": "11:00",
      "aircraftType": "B787-9"
    }
  ]
}
```

**字段说明:**
- `flightNumber`: 航班号
- `origin`: 出发地IATA代码(3字母)
- `destination`: 目的地IATA代码(3字母)
- `departureTime`: 起飞时间 (HH:MM格式)
- `arrivalTime`: 到达时间 (HH:MM格式,跨天用+1标记)
- `aircraftType`: 执飞飞机型号(必须在aircrafts.json中存在)

---

### 3. crew.json - 机组成员配置

```json
{
  "crew": [
    {
      "id": "P001",
      "name": "Captain Zhang Wei",
      "role": "PILOT",
      "qualifications": ["B787-9", "B787-8", "B777-300ER"]
    },
    {
      "id": "C001",
      "name": "Jessica Wang",
      "role": "CABIN_CREW",
      "qualifications": []
    }
  ]
}
```

**字段说明:**
- `id`: 员工ID (P开头=飞行员, C开头=乘务员)
- `name`: 姓名
- `role`: 角色 (`PILOT` 或 `CABIN_CREW`)
- `qualifications`: 资质列表(飞行员填写可驾驶机型,乘务员为空)

---

## 🔧 如何修改数据

### 方法1: 直接编辑JSON文件
1. 用文本编辑器打开对应的JSON文件
2. 按照格式添加或修改数据
3. **保存文件**
4. 重新运行程序即可生效

### 方法2: 使用JSON编辑器
- 推荐使用: VS Code, Notepad++, Sublime Text
- 这些编辑器有JSON语法高亮和格式检查功能

---

## ⚠️ 注意事项

### 1. JSON格式要求
- **严格遵守JSON语法** (逗号、引号、括号)
- 最后一项**不要**加逗号
- 字符串必须用**双引号**

### 2. 数据一致性
- `flights.json`中的`aircraftType`必须在`aircrafts.json`中存在
- 机场代码必须是标准的3字母IATA代码
- 时间格式统一为 "HH:MM"

### 3. 备用机制
如果JSON文件加载失败,程序会自动使用硬编码的默认数据

---

## 📊 常用机场IATA代码

| 代码 | 机场 | 城市 | 国家 |
|-----|------|------|------|
| PEK | 北京首都国际机场 | 北京 | 中国 |
| PVG | 上海浦东国际机场 | 上海 | 中国 |
| CAN | 广州白云国际机场 | 广州 | 中国 |
| HKG | 香港国际机场 | 香港 | 中国 |
| LAX | 洛杉矶国际机场 | 洛杉矶 | 美国 |
| JFK | 肯尼迪国际机场 | 纽约 | 美国 |
| LHR | 希思罗机场 | 伦敦 | 英国 |
| CDG | 戴高乐机场 | 巴黎 | 法国 |
| NRT | 成田国际机场 | 东京 | 日本 |
| ICN | 仁川国际机场 | 首尔 | 韩国 |

更多机场代码见 `data/airports.json`

---

## 🚀 快速开始

### 添加新航班示例:

1. 打开 `data/flights.json`
2. 在最后一个航班后添加:

```json
    ,
    {
      "flightNumber": "MU588",
      "origin": "PVG",
      "destination": "SFO",
      "departureTime": "14:00",
      "arrivalTime": "10:00",
      "aircraftType": "B787-9"
    }
```

3. 保存并运行程序

---

## 🛠️ 编译和运行

```bash
# 编译 (已包含DataLoader)
g++ -g src/*.cpp -I include -o airline_reservation.exe -static-libgcc -static-libstdc++

# 或使用VS Code
Ctrl+Shift+B

# 运行
./airline_reservation.exe
```

---

## 📦 部署清单

发布程序时需要包含:
- ✅ `airline_reservation.exe`
- ✅ `data/` 文件夹及其中的所有JSON文件
- ✅ README.md (可选)

---

## 🐛 常见问题

**Q: 程序提示"无法打开文件"?**  
A: 确保data文件夹和exe文件在同一目录,且JSON文件存在

**Q: 数据没有生效?**  
A: 检查JSON格式是否正确,可以用在线JSON验证器检查

**Q: 可以删除某些数据吗?**  
A: 可以,但要确保其他数据不引用被删除的项(如删除飞机前先删除使用该飞机的航班)

---

## 📞 技术支持

如有问题,请检查:
1. JSON文件格式是否正确
2. 文件路径是否正确
3. 数据间的引用关系是否完整
