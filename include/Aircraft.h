#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include <vector>
#include <string>
#include "Seat.h"

// 飞机类
class Aircraft {
public:
    // 构造函数
    Aircraft(const std::string& type, int firstClassRows, int businessClassRows, int premiumEconomyRows, int economyClassRows, int seatsPerRow);

    // 获取飞机型号
    std::string getType() const;

    // 显示座位图
    void displaySeatMap() const;

    // 预订座位
    bool bookSeat(int row, char col);

    // 取消预订座位
    bool unbookSeat(int row, char col);

    // 获取座位
    Seat* getSeat(int row, char col);

    // 获取总座位数
    int getTotalSeats() const;

    // 按类型获取座位数
    int getSeatCountByType(SeatType type) const;

    // 获取舱位配置信息 (用于保存到CSV)
    int getFirstClassRows() const { return firstClassRows; }
    int getBusinessClassRows() const { return businessClassRows; }
    int getPremiumEconomyRows() const { return premiumEconomyRows; }
    int getEconomyClassRows() const { return economyClassRows; }
    int getSeatsPerRow() const { return seatsPerRow; }

private:
    std::string type; // 飞机型号
    std::vector<std::vector<Seat>> seats; // 座位图 (二维数组)
    int firstClassRows;
    int businessClassRows;
    int premiumEconomyRows;
    int economyClassRows;
    int seatsPerRow;
};

#endif // AIRCRAFT_H
