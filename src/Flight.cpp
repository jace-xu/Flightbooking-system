#include "Flight.h"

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
