#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <vector>
#include "Aircraft.h"
#include "Passenger.h"
#include "Crew.h"

// 航班类
class Flight {
public:
    // 构造函数
    Flight(const std::string& flightNumber, const std::string& origin, const std::string& destination, const std::string& departureTime, const std::string& arrivalTime, Aircraft* aircraft);

    // 获取航班号
    std::string getFlightNumber() const;

    // 获取出发地
    std::string getOrigin() const;

    // 获取目的地
    std::string getDestination() const;

    // 获取出发时间
    std::string getDepartureTime() const;

    // 获取到达时间
    std::string getArrivalTime() const;

    // 获取飞机信息
    Aircraft* getAircraft() const;

    // 分配机组
    void assignCrew(const std::vector<Crew*>& crew);

    // 查看机组
    void viewCrew() const;

private:
    std::string flightNumber;   // 航班号
    std::string origin;         // 出发地
    std::string destination;    // 目的地
    std::string departureTime;  // 出发时间
    std::string arrivalTime;    // 到达时间
    Aircraft* aircraft;         // 执飞飞机
    std::vector<Crew*> assignedCrew; // 分配的机组成员
};

#endif // FLIGHT_H
