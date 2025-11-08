#!/usr/bin/env python
# -*- coding: utf-8 -*-
import random
from datetime import datetime, timedelta

# CA989航班信息
FLIGHT_NUMBER = "CA989"
FLIGHT_DATE = "2025-11-10"
ORIGIN = "PEK"
DESTINATION = "LAX"

# B787-9座位配置
FIRST_CLASS_ROWS = 8
BUSINESS_CLASS_ROWS = 24
PREMIUM_ECONOMY_ROWS = 16
ECONOMY_CLASS_ROWS = 46
SEATS_PER_ROW = 9

# 座位字母 (9座宽体机配置: A-B-C 走道 D-E-F 走道 G-H-I)
SEAT_LETTERS = ['A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I']

# 总座位数: 846
# 60% 填充率: 507 个座位
# 按比例分配:
# 头等舱 72座 * 0.6 = 43 座
# 商务舱 216座 * 0.6 = 130 座
# 超级经济舱 144座 * 0.6 = 86 座
# 经济舱 414座 * 0.6 = 248 座

TARGET_FIRST = 43
TARGET_BUSINESS = 130
TARGET_PREMIUM = 86
TARGET_ECONOMY = 248

# 姓名列表
CHINESE_NAMES = [
    "Wang Lei", "Li Qing", "Zhang Hui", "Liu Xin", "Chen Yang", "Zhao Min", "Sun Wei", "Zhou Jie",
    "Wu Tao", "Xu Feng", "Huang Mei", "Zhu Hong", "Lin Yan", "Gao Peng", "Ma Chao", "Tang Jun",
    "Cao Li", "Song Hua", "Liang Ming", "Han Yu", "Deng Fang", "Xie Bo", "Pan Ling", "Zou Xia",
    "Kong Rui", "Shi Gang", "Ren Nan", "Luo Ping", "Meng Jing", "Qin Wei", "Jiang Shan", "Cui Yun",
    "Tan Ke", "Xia Lu", "Zhong Hao", "Qian Zhen", "Bai Chen", "Kang Xu", "Feng Shu", "Dai Long",
    "Yan Mei", "He Jun", "Shao Wen", "Gu Lan", "Jin Tian", "Wan Xi", "Fan Yi", "Wei Qi",
    "Yue Ran", "Wen Li", "Xiong Fei", "Niu Kai", "Shen Yu", "Fu Jia", "Peng Yao", "Lu Dan"
]

US_NAMES = [
    "Michael Johnson", "Emily Williams", "Daniel Brown", "Olivia Davis", "Matthew Miller", 
    "Sophia Wilson", "Andrew Moore", "Isabella Taylor", "Joshua Anderson", "Mia Thomas",
    "David Jackson", "Charlotte White", "James Harris", "Amelia Martin", "Ryan Thompson",
    "Harper Garcia", "Alexander Martinez", "Evelyn Robinson", "Nicholas Clark", "Abigail Rodriguez",
    "Tyler Lewis", "Ella Lee", "Kevin Walker", "Grace Hall", "Brandon Allen", "Chloe Young",
    "Justin King", "Ava Wright", "Aaron Lopez", "Madison Hill", "Eric Scott", "Lily Green",
    "Brian Adams", "Zoey Baker", "Steven Gonzalez", "Natalie Nelson", "Adam Carter", "Hannah Mitchell"
]

EUROPEAN_NAMES = [
    "Oliver Schmidt", "Emma Müller", "Lucas Weber", "Sophie Fischer", "Felix Wagner",
    "Mia Becker", "Noah Schulz", "Hannah Hoffmann", "Leon Koch", "Lena Werner",
    "Paul Bernard", "Julie Dubois", "Antoine Thomas", "Camille Robert", "Louis Richard",
    "Chloe Petit", "Hugo Laurent", "Emma Simon", "Arthur Michel", "Lea Moreau"
]

JAPANESE_NAMES = [
    "Tanaka Hiroshi", "Suzuki Yuki", "Sato Kenji", "Watanabe Akiko", "Ito Takeshi",
    "Yamamoto Naomi", "Nakamura Daisuke", "Kobayashi Eri", "Kato Masahiro", "Yoshida Misaki"
]

# 常旅客等级
LOYALTY_STATUSES = ["NONE", "SILVER", "GOLD", "PLATINUM"]
LOYALTY_WEIGHTS = [0.4, 0.3, 0.2, 0.1]  # 权重分配

# 订单状态
ORDER_STATUSES = ["CHECKED_IN", "PAID", "PENDING_PAYMENT"]
ORDER_STATUS_WEIGHTS = [0.7, 0.2, 0.1]  # 大部分已值机，少部分已付款，很少待付款

def generate_passport_number(region):
    """根据地区生成护照号"""
    if region == 'CN':
        return f"G{random.randint(50000000, 99999999)}"
    elif region == 'US':
        return f"P{random.randint(50000000, 99999999)}"
    elif region == 'EU':
        return f"E{random.randint(50000000, 99999999)}"
    elif region == 'JP':
        return f"J{random.randint(50000000, 99999999)}"

def generate_seat_number(cabin_type, seat_index):
    """生成座位号"""
    if cabin_type == "FIRST_CLASS":
        row = (seat_index // SEATS_PER_ROW) + 1
    elif cabin_type == "BUSINESS_CLASS":
        row = (seat_index // SEATS_PER_ROW) + FIRST_CLASS_ROWS + 1
    elif cabin_type == "PREMIUM_ECONOMY":
        row = (seat_index // SEATS_PER_ROW) + FIRST_CLASS_ROWS + BUSINESS_CLASS_ROWS + 1
    else:  # ECONOMY_CLASS
        row = (seat_index // SEATS_PER_ROW) + FIRST_CLASS_ROWS + BUSINESS_CLASS_ROWS + PREMIUM_ECONOMY_ROWS + 1
    
    col = SEAT_LETTERS[seat_index % SEATS_PER_ROW]
    return f"{row}{col}"

def generate_order_number(index):
    """生成订单号"""
    return f"ORD2025110800{index:03d}"

def generate_datetime(days_before=0, hours=0):
    """生成日期时间字符串"""
    base_date = datetime(2025, 11, 10, 8, 0, 0)  # 航班日期早上8点
    offset = timedelta(days=-days_before, hours=-hours)
    return (base_date + offset).strftime("%Y-%m-%d %H:%M:%S")

def generate_credit_card():
    """生成信用卡后4位"""
    return f"{random.randint(1000, 9999)}"

def calculate_price(seat_type, loyalty_status):
    """计算票价（基于舱位和会员等级）"""
    # 基础价格（PEK-LAX 约10000公里）
    base_prices = {
        "FIRST_CLASS": 3520.0,
        "BUSINESS_CLASS": 2200.0,
        "PREMIUM_ECONOMY": 1320.0,
        "ECONOMY_CLASS": 880.0
    }
    
    # 会员折扣
    discounts = {
        "NONE": 1.0,
        "SILVER": 0.9,
        "GOLD": 0.85,
        "PLATINUM": 0.8
    }
    
    base_price = base_prices[seat_type]
    discount = discounts[loyalty_status]
    return round(base_price * discount, 2)

def generate_data():
    """生成所有数据"""
    passengers = []
    reservations = []
    orders = []
    
    # 用于追踪已使用的护照号
    used_passports = set()
    
    # 准备所有姓名池
    all_names = {
        'CN': CHINESE_NAMES.copy(),
        'US': US_NAMES.copy(),
        'EU': EUROPEAN_NAMES.copy(),
        'JP': JAPANESE_NAMES.copy()
    }
    
    # 打乱姓名顺序
    for region in all_names:
        random.shuffle(all_names[region])
    
    name_counters = {'CN': 0, 'US': 0, 'EU': 0, 'JP': 0}
    
    # 地区分配权重（北京到洛杉矶：中国乘客较多，美国次之）
    regions = ['CN', 'US', 'EU', 'JP']
    region_weights = [0.5, 0.3, 0.15, 0.05]
    
    order_counter = 1
    
    # 生成头等舱乘客
    print("# Generating First Class passengers...")
    first_seats = []
    for i in range(FIRST_CLASS_ROWS * SEATS_PER_ROW):
        first_seats.append(i)
    random.shuffle(first_seats)
    first_seats = first_seats[:TARGET_FIRST]
    
    for seat_index in first_seats:
        region = random.choices(regions, weights=region_weights)[0]
        name = all_names[region][name_counters[region] % len(all_names[region])]
        name_counters[region] += 1
        
        passport = generate_passport_number(region)
        while passport in used_passports:
            passport = generate_passport_number(region)
        used_passports.add(passport)
        
        loyalty = random.choices(LOYALTY_STATUSES, weights=LOYALTY_WEIGHTS)[0]
        seat_number = generate_seat_number("FIRST_CLASS", seat_index)
        order_number = generate_order_number(order_counter)
        order_counter += 1
        
        # 生成乘客
        passengers.append({
            'passportNumber': passport,
            'name': name,
            'loyaltyStatus': loyalty
        })
        
        # 生成预订
        status = random.choices(ORDER_STATUSES, weights=ORDER_STATUS_WEIGHTS)[0]
        reservations.append({
            'flightNumber': FLIGHT_NUMBER,
            'seatNumber': seat_number,
            'passportNumber': passport,
            'status': 'CONFIRMED'
        })
        
        # 生成订单
        days_before = random.randint(1, 30)
        create_time = generate_datetime(days_before, random.randint(0, 23))
        
        price = calculate_price("FIRST_CLASS", loyalty)
        
        if status == "CHECKED_IN":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = generate_datetime(0, random.randint(-2, -1))  # 值机时间在航班前1-2小时
            credit_card = generate_credit_card()
        elif status == "PAID":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = ""
            credit_card = generate_credit_card()
        else:  # PENDING_PAYMENT
            payment_time = ""
            checkin_time = ""
            credit_card = ""
        
        orders.append({
            'orderNumber': order_number,
            'passportNumber': passport,
            'flightNumber': FLIGHT_NUMBER,
            'flightDate': FLIGHT_DATE,
            'seatNumber': seat_number,
            'seatType': 'FIRST_CLASS',
            'status': status,
            'createTime': create_time,
            'paymentTime': payment_time,
            'checkInTime': checkin_time,
            'creditCardLast4': credit_card,
            'ticketPrice': price
        })
    
    # 生成商务舱乘客
    print("# Generating Business Class passengers...")
    business_seats = []
    for i in range(BUSINESS_CLASS_ROWS * SEATS_PER_ROW):
        business_seats.append(i)
    random.shuffle(business_seats)
    business_seats = business_seats[:TARGET_BUSINESS]
    
    for seat_index in business_seats:
        region = random.choices(regions, weights=region_weights)[0]
        name = all_names[region][name_counters[region] % len(all_names[region])]
        name_counters[region] += 1
        
        passport = generate_passport_number(region)
        while passport in used_passports:
            passport = generate_passport_number(region)
        used_passports.add(passport)
        
        loyalty = random.choices(LOYALTY_STATUSES, weights=LOYALTY_WEIGHTS)[0]
        seat_number = generate_seat_number("BUSINESS_CLASS", seat_index)
        order_number = generate_order_number(order_counter)
        order_counter += 1
        
        passengers.append({
            'passportNumber': passport,
            'name': name,
            'loyaltyStatus': loyalty
        })
        
        status = random.choices(ORDER_STATUSES, weights=ORDER_STATUS_WEIGHTS)[0]
        reservations.append({
            'flightNumber': FLIGHT_NUMBER,
            'seatNumber': seat_number,
            'passportNumber': passport,
            'status': 'CONFIRMED'
        })
        
        days_before = random.randint(1, 30)
        create_time = generate_datetime(days_before, random.randint(0, 23))
        price = calculate_price("BUSINESS_CLASS", loyalty)
        
        if status == "CHECKED_IN":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = generate_datetime(0, random.randint(-2, -1))
            credit_card = generate_credit_card()
        elif status == "PAID":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = ""
            credit_card = generate_credit_card()
        else:
            payment_time = ""
            checkin_time = ""
            credit_card = ""
        
        orders.append({
            'orderNumber': order_number,
            'passportNumber': passport,
            'flightNumber': FLIGHT_NUMBER,
            'flightDate': FLIGHT_DATE,
            'seatNumber': seat_number,
            'seatType': 'BUSINESS_CLASS',
            'status': status,
            'createTime': create_time,
            'paymentTime': payment_time,
            'checkInTime': checkin_time,
            'creditCardLast4': credit_card,
            'ticketPrice': price
        })
    
    # 生成超级经济舱乘客
    print("# Generating Premium Economy passengers...")
    premium_seats = []
    for i in range(PREMIUM_ECONOMY_ROWS * SEATS_PER_ROW):
        premium_seats.append(i)
    random.shuffle(premium_seats)
    premium_seats = premium_seats[:TARGET_PREMIUM]
    
    for seat_index in premium_seats:
        region = random.choices(regions, weights=region_weights)[0]
        name = all_names[region][name_counters[region] % len(all_names[region])]
        name_counters[region] += 1
        
        passport = generate_passport_number(region)
        while passport in used_passports:
            passport = generate_passport_number(region)
        used_passports.add(passport)
        
        loyalty = random.choices(LOYALTY_STATUSES, weights=LOYALTY_WEIGHTS)[0]
        seat_number = generate_seat_number("PREMIUM_ECONOMY", seat_index)
        order_number = generate_order_number(order_counter)
        order_counter += 1
        
        passengers.append({
            'passportNumber': passport,
            'name': name,
            'loyaltyStatus': loyalty
        })
        
        status = random.choices(ORDER_STATUSES, weights=ORDER_STATUS_WEIGHTS)[0]
        reservations.append({
            'flightNumber': FLIGHT_NUMBER,
            'seatNumber': seat_number,
            'passportNumber': passport,
            'status': 'CONFIRMED'
        })
        
        days_before = random.randint(1, 30)
        create_time = generate_datetime(days_before, random.randint(0, 23))
        price = calculate_price("PREMIUM_ECONOMY", loyalty)
        
        if status == "CHECKED_IN":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = generate_datetime(0, random.randint(-2, -1))
            credit_card = generate_credit_card()
        elif status == "PAID":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = ""
            credit_card = generate_credit_card()
        else:
            payment_time = ""
            checkin_time = ""
            credit_card = ""
        
        orders.append({
            'orderNumber': order_number,
            'passportNumber': passport,
            'flightNumber': FLIGHT_NUMBER,
            'flightDate': FLIGHT_DATE,
            'seatNumber': seat_number,
            'seatType': 'PREMIUM_ECONOMY',
            'status': status,
            'createTime': create_time,
            'paymentTime': payment_time,
            'checkInTime': checkin_time,
            'creditCardLast4': credit_card,
            'ticketPrice': price
        })
    
    # 生成经济舱乘客
    print("# Generating Economy Class passengers...")
    economy_seats = []
    for i in range(ECONOMY_CLASS_ROWS * SEATS_PER_ROW):
        economy_seats.append(i)
    random.shuffle(economy_seats)
    economy_seats = economy_seats[:TARGET_ECONOMY]
    
    for seat_index in economy_seats:
        region = random.choices(regions, weights=region_weights)[0]
        name = all_names[region][name_counters[region] % len(all_names[region])]
        name_counters[region] += 1
        
        passport = generate_passport_number(region)
        while passport in used_passports:
            passport = generate_passport_number(region)
        used_passports.add(passport)
        
        loyalty = random.choices(LOYALTY_STATUSES, weights=LOYALTY_WEIGHTS)[0]
        seat_number = generate_seat_number("ECONOMY_CLASS", seat_index)
        order_number = generate_order_number(order_counter)
        order_counter += 1
        
        passengers.append({
            'passportNumber': passport,
            'name': name,
            'loyaltyStatus': loyalty
        })
        
        status = random.choices(ORDER_STATUSES, weights=ORDER_STATUS_WEIGHTS)[0]
        reservations.append({
            'flightNumber': FLIGHT_NUMBER,
            'seatNumber': seat_number,
            'passportNumber': passport,
            'status': 'CONFIRMED'
        })
        
        days_before = random.randint(1, 30)
        create_time = generate_datetime(days_before, random.randint(0, 23))
        price = calculate_price("ECONOMY_CLASS", loyalty)
        
        if status == "CHECKED_IN":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = generate_datetime(0, random.randint(-2, -1))
            credit_card = generate_credit_card()
        elif status == "PAID":
            payment_time = generate_datetime(days_before - random.randint(0, 5), random.randint(0, 23))
            checkin_time = ""
            credit_card = generate_credit_card()
        else:
            payment_time = ""
            checkin_time = ""
            credit_card = ""
        
        orders.append({
            'orderNumber': order_number,
            'passportNumber': passport,
            'flightNumber': FLIGHT_NUMBER,
            'flightDate': FLIGHT_DATE,
            'seatNumber': seat_number,
            'seatType': 'ECONOMY_CLASS',
            'status': status,
            'createTime': create_time,
            'paymentTime': payment_time,
            'checkInTime': checkin_time,
            'creditCardLast4': credit_card,
            'ticketPrice': price
        })
    
    return passengers, reservations, orders

def print_csv_data(passengers, reservations, orders):
    """打印CSV格式的数据"""
    
    # 打印乘客数据
    print("\n" + "="*80)
    print("PASSENGERS.CSV")
    print("="*80)
    print("passportNumber,name,loyaltyStatus")
    for p in passengers:
        print(f"{p['passportNumber']},{p['name']},{p['loyaltyStatus']}")
    
    # 打印预订数据
    print("\n" + "="*80)
    print("RESERVATIONS.CSV")
    print("="*80)
    print("flightNumber,seatReservations")
    
    # 合并所有座位预订到一行
    seat_reservations = []
    for r in reservations:
        seat_reservations.append(f"{r['seatNumber']}:{r['passportNumber']}:{r['status']}")
    print(f"{FLIGHT_NUMBER},\"{','.join(seat_reservations)}\"")
    
    # 打印订单数据
    print("\n" + "="*80)
    print("ORDERS.CSV")
    print("="*80)
    print("orderNumber,passportNumber,flightNumber,flightDate,seatNumber,seatType,status,createTime,paymentTime,checkInTime,creditCardLast4,ticketPrice")
    for o in orders:
        print(f"{o['orderNumber']},{o['passportNumber']},{o['flightNumber']},{o['flightDate']},{o['seatNumber']},{o['seatType']},{o['status']},{o['createTime']},{o['paymentTime']},{o['checkInTime']},{o['creditCardLast4']},{o['ticketPrice']:.2f}")
    
    # 打印统计信息
    print("\n" + "="*80)
    print("STATISTICS")
    print("="*80)
    print(f"Total passengers: {len(passengers)}")
    print(f"Total reservations: {len(reservations)}")
    print(f"Total orders: {len(orders)}")
    print(f"\nCabin breakdown:")
    print(f"  First Class: {TARGET_FIRST} seats ({TARGET_FIRST/846*100:.1f}%)")
    print(f"  Business Class: {TARGET_BUSINESS} seats ({TARGET_BUSINESS/846*100:.1f}%)")
    print(f"  Premium Economy: {TARGET_PREMIUM} seats ({TARGET_PREMIUM/846*100:.1f}%)")
    print(f"  Economy Class: {TARGET_ECONOMY} seats ({TARGET_ECONOMY/846*100:.1f}%)")
    print(f"\nTotal occupied: {len(passengers)}/846 seats ({len(passengers)/846*100:.1f}%)")
    
    status_count = {}
    for o in orders:
        status = o['status']
        status_count[status] = status_count.get(status, 0) + 1
    
    print(f"\nOrder status breakdown:")
    for status, count in status_count.items():
        print(f"  {status}: {count} ({count/len(orders)*100:.1f}%)")

if __name__ == "__main__":
    print("Generating CA989 flight data...")
    print(f"Flight: {FLIGHT_NUMBER}")
    print(f"Route: {ORIGIN} -> {DESTINATION}")
    print(f"Date: {FLIGHT_DATE}")
    print(f"Aircraft: B787-9")
    print(f"Target occupancy: 60% (507/846 seats)")
    print()
    
    passengers, reservations, orders = generate_data()
    print_csv_data(passengers, reservations, orders)
