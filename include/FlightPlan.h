#ifndef FLIGHT_PLAN_H
#define FLIGHT_PLAN_H

#include "Flight.h"
#include <string>
#include <vector>

// 飞行计划类
class FlightPlan {
public:
    // 构造函数
    FlightPlan(Flight* flight);

    // 设置备降机场
    void setAlternateAirports(const std::vector<std::string>& airports);

    // 显示飞行计划
    void display() const;

    // 显示飞行计划(带乘客数量)
    void displayWithPassengerCount(int passengerCount) const;

private:
    Flight* flight; // 关联的航班
    std::string route; // 计划航路 (模拟)
    std::string cruisingAltitude; // 巡航高度 (模拟)
    std::string cruisingSpeed; // 巡航速度 (模拟)
    double estimatedFuel; // 预计燃油 (模拟)
    std::vector<std::string> alternateAirports; // 备降机场
};

#endif // FLIGHT_PLAN_H
