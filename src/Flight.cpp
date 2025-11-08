#include "Flight.h"
#include <iostream>

// 构造函数
Flight::Flight(const std::string& flightNumber, const std::string& origin, const std::string& destination, const std::string& departureTime, const std::string& arrivalTime, Aircraft* aircraft, const std::string& flightDate)
    : flightNumber(flightNumber), origin(origin), destination(destination), departureTime(departureTime), arrivalTime(arrivalTime), aircraft(aircraft), flightDate(flightDate),
      originAirport(nullptr), destinationAirport(nullptr), estimatedFuel(0.0) {}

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

// 获取航班日期
std::string Flight::getFlightDate() const {
    return flightDate;
}

// 设置航班日期
void Flight::setFlightDate(const std::string& date) {
    this->flightDate = date;
}

// 获取飞机信息
Aircraft* Flight::getAircraft() const {
    return aircraft;
}

// 获取航路
std::string Flight::getRoute() const {
    return route;
}

// 获取巡航高度
std::string Flight::getCruisingAltitude() const {
    return cruisingAltitude;
}

// 获取巡航速度
std::string Flight::getCruisingSpeed() const {
    return cruisingSpeed;
}

// 获取预计燃油
double Flight::getEstimatedFuel() const {
    return estimatedFuel;
}

// 获取备降机场
std::vector<std::string> Flight::getAlternateAirports() const {
    return alternateAirports;
}

// 设置航路
void Flight::setRoute(const std::string& route) {
    this->route = route;
}

// 设置巡航高度
void Flight::setCruisingAltitude(const std::string& altitude) {
    this->cruisingAltitude = altitude;
}

// 设置巡航速度
void Flight::setCruisingSpeed(const std::string& speed) {
    this->cruisingSpeed = speed;
}

// 设置预计燃油
void Flight::setEstimatedFuel(double fuel) {
    this->estimatedFuel = fuel;
}

// 设置备降机场
void Flight::setAlternateAirports(const std::vector<std::string>& airports) {
    this->alternateAirports = airports;
}

// 分配机组
void Flight::assignCrew(const std::vector<Crew*>& crew) {
    assignedCrew = crew;
}

// 添加单个机组成员
void Flight::addCrewMember(Crew* crew) {
    if (crew) {
        assignedCrew.push_back(crew);
    }
}

// 获取机组成员列表
const std::vector<Crew*>& Flight::getAssignedCrew() const {
    return assignedCrew;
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

// 添加备降机场
void Flight::addAlternateAirport(const std::string& airportCode) {
    alternateAirports.push_back(airportCode);
}
