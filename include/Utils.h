#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>

// 定义座位类型
enum class SeatType {
    FIRST_CLASS,
    BUSINESS_CLASS,
    ECONOMY_CLASS
};

// 定义预订状态
enum class ReservationStatus {
    PENDING,    // 待确认
    CONFIRMED,  // 已确认
    CANCELLED,  // 已取消
    WAITLISTED  // 候补
};

// 定义常旅客等级
enum class LoyaltyStatus {
    NONE,
    SILVER,
    GOLD,
    PLATINUM
};

#endif // UTILS_H
