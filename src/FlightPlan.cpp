#include "FlightPlan.h"
#include <iostream>
#include <iomanip>

// 构造函数
FlightPlan::FlightPlan(Flight* flight) : flight(flight) {
    // 从Flight对象读取飞行计划数据
    this->route = flight->getRoute();
    this->cruisingAltitude = flight->getCruisingAltitude();
    this->cruisingSpeed = flight->getCruisingSpeed();
    this->estimatedFuel = flight->getEstimatedFuel();
    this->alternateAirports = flight->getAlternateAirports();
}

// 设置备降机场
void FlightPlan::setAlternateAirports(const std::vector<std::string>& airports) {
    this->alternateAirports = airports;
}

// 显示飞行计划
void FlightPlan::display() const {
    if (!flight) return;

    std::cout << "\n========================================================" << std::endl;
    std::cout << "                 OPERATIONAL FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << std::left;

    // 航班基本信息
    std::cout << std::setw(20) << "FLIGHT" << std::setw(20) << "DATE" << std::setw(20) << "AIRCRAFT" << std::endl;
    std::cout << std::setw(20) << flight->getFlightNumber() << std::setw(20) << "2025-11-07" << std::setw(20) << flight->getAircraft()->getType() << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 航线
    std::cout << std::setw(20) << "DEPARTURE" << std::setw(20) << "DESTINATION" << std::setw(20) << "SCHEDULED TIME (DEP-ARR)" << std::endl;
    std::cout << std::setw(20) << flight->getOrigin() << std::setw(20) << flight->getDestination() << std::setw(20) << (flight->getDepartureTime() + "-" + flight->getArrivalTime()) << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 飞行参数
    std::cout << "PLANNED ROUTE: " << route << std::endl;
    std::cout << "CRUISING ALTITUDE: " << cruisingAltitude << std::endl;
    std::cout << "CRUISING SPEED: " << cruisingSpeed << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 燃油计划
    std::cout << "FUEL PLAN:" << std::endl;
    std::cout << "  - TRIP FUEL: " << std::fixed << std::setprecision(1) << estimatedFuel << " KG" << std::endl;
    std::cout << "  - CONTINGENCY (5%): " << estimatedFuel * 0.05 << " KG" << std::endl;
    std::cout << "  - ALTERNATE FUEL: " << 1200.0 << " KG" << std::endl;
    std::cout << "  - FINAL RESERVE: " << 800.0 << " KG" << std::endl;
    std::cout << "  - TOTAL FUEL ON BOARD: " << estimatedFuel * 1.05 + 2000.0 << " KG" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 备降机场
    std::cout << "ALTERNATE AIRPORTS:" << std::endl;
    if (alternateAirports.empty()) {
        std::cout << "  - NONE PLANNED" << std::endl;
    } else {
        for (const auto& airport : alternateAirports) {
            std::cout << "  - " << airport << std::endl;
        }
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 载荷
    std::cout << "PAYLOAD & CREW:" << std::endl;
    flight->viewCrew(); // 复用查看机组的功能
    std::cout << "--------------------------------------------------------" << std::endl;

    std::cout << "                 END OF FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
}
