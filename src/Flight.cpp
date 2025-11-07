#include "Flight.h"
#include <iostream>

// 构造函数
Flight::Flight(const std::string& flightNumber, const std::string& origin, const std::string& destination, const std::string& departureTime, const std::string& arrivalTime, Aircraft* aircraft)
    : flightNumber(flightNumber), origin(origin), destination(destination), departureTime(departureTime), arrivalTime(arrivalTime), aircraft(aircraft) {}

// 获取航班号
std::string Flight::getFlightNumber() const {
    return flightNumber;
}

// 获取出发地
std::string Flight::getOrigin() const {
    return origin;
}

// 获取目的地
std::string Flight::getDestination() const {
    return destination;
}

// 获取出发时间
std::string Flight::getDepartureTime() const {
    return departureTime;
}

// 获取到达时间
std::string Flight::getArrivalTime() const {
    return arrivalTime;
}

// 获取飞机信息
Aircraft* Flight::getAircraft() const {
    return aircraft;
}

// 分配机组
void Flight::assignCrew(const std::vector<Crew*>& crew) {
    assignedCrew = crew;
}

// 查看机组
void Flight::viewCrew() const {
    std::cout << "Assigned crew for flight " << flightNumber << ":" << std::endl;
    if (assignedCrew.empty()) {
        std::cout << "  No crew assigned." << std::endl;
        return;
    }
    for (const auto& member : assignedCrew) {
        std::cout << "  - " << member->getName() << " (" << member->getId() << "), Role: "
                  << (member->getRole() == CrewRole::PILOT ? "Pilot" : "Cabin Crew") << std::endl;
    }
}
