#include "FlightPlan.h"
#include "FlightCalculator.h"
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

    Airport* originAirport = flight->getOriginAirport();
    Airport* destAirport = flight->getDestinationAirport();
    Aircraft* aircraft = flight->getAircraft();
    
    std::cout << "\n========================================================" << std::endl;
    std::cout << "                 OPERATIONAL FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << std::left;

    // 航班基本信息
    std::cout << std::setw(20) << "FLIGHT" << std::setw(20) << "DATE" << std::setw(20) << "AIRCRAFT" << std::endl;
    std::cout << std::setw(20) << flight->getFlightNumber() << std::setw(20) << "2025-11-08" << std::setw(20) << aircraft->getType() << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 航线信息
    std::cout << std::setw(20) << "DEPARTURE" << std::setw(20) << "DESTINATION" << std::setw(20) << "SCHEDULED TIME" << std::endl;
    if (originAirport && destAirport) {
        std::cout << std::setw(20) << (flight->getOrigin() + " - " + originAirport->getCity()) 
                  << std::setw(20) << (flight->getDestination() + " - " + destAirport->getCity())
                  << std::setw(20) << (flight->getDepartureTime() + " - " + flight->getArrivalTime()) << std::endl;
    } else {
        std::cout << std::setw(20) << flight->getOrigin() 
                  << std::setw(20) << flight->getDestination()
                  << std::setw(20) << (flight->getDepartureTime() + " - " + flight->getArrivalTime()) << std::endl;
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 计算距离和飞行时间
    double distance = 0.0;
    double flightTime = 0.0;
    if (originAirport && destAirport) {
        distance = FlightCalculator::calculateDistance(originAirport, destAirport);
        flightTime = FlightCalculator::calculateFlightTime(distance, aircraft->getCruiseSpeed());
        
        std::cout << "DISTANCE: " << std::fixed << std::setprecision(1) << distance << " km" << std::endl;
        std::cout << "ESTIMATED FLIGHT TIME: " << std::fixed << std::setprecision(1) << flightTime 
                  << " hours (" << static_cast<int>(flightTime * 60) << " minutes)" << std::endl;
        std::cout << "--------------------------------------------------------" << std::endl;
    }

    // 飞行参数
    std::cout << "PLANNED ROUTE: " << route << std::endl;
    std::cout << "CRUISING ALTITUDE: " << cruisingAltitude << std::endl;
    std::cout << "CRUISING SPEED: " << cruisingSpeed << " (" << std::fixed << std::setprecision(0) 
              << aircraft->getCruiseSpeed() << " km/h)" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 计算实际燃油需求
    int passengerCount = 0; // TODO: 从预订系统获取实际乘客数
    double actualFuelNeeded = 0.0;
    if (distance > 0) {
        actualFuelNeeded = FlightCalculator::calculateFuelRequired(distance, aircraft->getFuelCoefficient(), passengerCount);
    }
    
    // 燃油计划
    std::cout << "FUEL PLAN:" << std::endl;
    if (actualFuelNeeded > 0) {
        std::cout << "  - TRIP FUEL: " << std::fixed << std::setprecision(1) << actualFuelNeeded << " KG" << std::endl;
        std::cout << "  - CONTINGENCY (5%): " << actualFuelNeeded * 0.05 << " KG" << std::endl;
        std::cout << "  - ALTERNATE FUEL: " << 1200.0 << " KG" << std::endl;
        std::cout << "  - FINAL RESERVE: " << 800.0 << " KG" << std::endl;
        std::cout << "  - TOTAL FUEL ON BOARD: " << actualFuelNeeded + 2000.0 << " KG" << std::endl;
    } else if (estimatedFuel > 0) {
        std::cout << "  - TRIP FUEL: " << std::fixed << std::setprecision(1) << estimatedFuel << " KG" << std::endl;
        std::cout << "  - CONTINGENCY (5%): " << estimatedFuel * 0.05 << " KG" << std::endl;
        std::cout << "  - ALTERNATE FUEL: " << 1200.0 << " KG" << std::endl;
        std::cout << "  - FINAL RESERVE: " << 800.0 << " KG" << std::endl;
        std::cout << "  - TOTAL FUEL ON BOARD: " << estimatedFuel + 2000.0 << " KG" << std::endl;
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 重量信息
    std::cout << "WEIGHT & BALANCE:" << std::endl;
    std::cout << "  - AIRCRAFT EMPTY WEIGHT: " << std::fixed << std::setprecision(0) << aircraft->getEmptyWeight() << " KG" << std::endl;
    double fuelWeight = (actualFuelNeeded > 0) ? actualFuelNeeded : estimatedFuel;
    double takeoffWeight = FlightCalculator::calculateTakeoffWeight(aircraft->getEmptyWeight(), fuelWeight, passengerCount, 0);
    std::cout << "  - FUEL WEIGHT: " << fuelWeight << " KG" << std::endl;
    std::cout << "  - PASSENGER/CARGO WEIGHT: " << passengerCount * 100 << " KG" << std::endl;
    std::cout << "  - ESTIMATED TAKEOFF WEIGHT: " << takeoffWeight << " KG" << std::endl;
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

    // 机场信息
    if (originAirport) {
        std::cout << "\nDEPARTURE AIRPORT INFORMATION:" << std::endl;
        std::cout << "  Airport: " << originAirport->getName() << std::endl;
        std::cout << "  ICAO: " << originAirport->getICAOCode() << std::endl;
        std::cout << "  Elevation: " << originAirport->getElevation() << " ft" << std::endl;
        std::cout << "  Primary Runway: " << originAirport->getPrimaryRunway() << std::endl;
        std::cout << "  Tower Frequency: " << originAirport->getTowerFreq() << " MHz" << std::endl;
        std::cout << "  Ground Frequency: " << originAirport->getGroundFreq() << " MHz" << std::endl;
        std::cout << "  ATIS Frequency: " << originAirport->getATISFreq() << " MHz" << std::endl;
    }
    
    if (destAirport) {
        std::cout << "\nARRIVAL AIRPORT INFORMATION:" << std::endl;
        std::cout << "  Airport: " << destAirport->getName() << std::endl;
        std::cout << "  ICAO: " << destAirport->getICAOCode() << std::endl;
        std::cout << "  Elevation: " << destAirport->getElevation() << " ft" << std::endl;
        std::cout << "  Primary Runway: " << destAirport->getPrimaryRunway() << std::endl;
        std::cout << "  Tower Frequency: " << destAirport->getTowerFreq() << " MHz" << std::endl;
        std::cout << "  Ground Frequency: " << destAirport->getGroundFreq() << " MHz" << std::endl;
        std::cout << "  ATIS Frequency: " << destAirport->getATISFreq() << " MHz" << std::endl;
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 机组信息
    std::cout << "\nCREW ASSIGNMENT:" << std::endl;
    flight->viewCrew();
    std::cout << "--------------------------------------------------------" << std::endl;

    std::cout << "                 END OF FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
}

// 显示飞行计划(带乘客数量)
void FlightPlan::displayWithPassengerCount(int actualPassengerCount) const {
    if (!flight) return;

    Airport* originAirport = flight->getOriginAirport();
    Airport* destAirport = flight->getDestinationAirport();
    Aircraft* aircraft = flight->getAircraft();
    
    std::cout << "\n========================================================" << std::endl;
    std::cout << "                 OPERATIONAL FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
    std::cout << std::left;

    // 航班基本信息
    std::cout << std::setw(20) << "FLIGHT" << std::setw(20) << "DATE" << std::setw(20) << "AIRCRAFT" << std::endl;
    std::cout << std::setw(20) << flight->getFlightNumber() 
              << std::setw(20) << "2025-11-08" 
              << std::setw(20) << aircraft->getType() << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 航路信息
    std::cout << "ROUTE INFORMATION:" << std::endl;
    std::cout << "  FROM: " << flight->getOrigin();
    if (originAirport) {
        std::cout << " (" << originAirport->getName() << ")";
    }
    std::cout << std::endl;
    std::cout << "  TO: " << flight->getDestination();
    if (destAirport) {
        std::cout << " (" << destAirport->getName() << ")";
    }
    std::cout << std::endl;
    
    // 计算距离
    double distance = 0;
    if (originAirport && destAirport) {
        distance = FlightCalculator::calculateDistance(originAirport, destAirport);
        std::cout << "  DISTANCE: " << std::fixed << std::setprecision(0) << distance << " KM" << std::endl;
    }

    std::cout << "  DEPARTURE: " << flight->getDepartureTime() << std::endl;
    std::cout << "  ARRIVAL: " << flight->getArrivalTime() << std::endl;
    
    // 计算飞行时间
    if (distance > 0 && aircraft->getCruiseSpeed() > 0) {
        double flightTime = FlightCalculator::calculateFlightTime(distance, aircraft->getCruiseSpeed());
        int hours = (int)flightTime;
        int minutes = (int)((flightTime - hours) * 60);
        std::cout << "  ESTIMATED FLIGHT TIME: " << hours << "H " << minutes << "M" << std::endl;
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 巡航信息
    std::cout << "CRUISE INFORMATION:" << std::endl;
    std::cout << "  ALTITUDE: " << cruisingAltitude << std::endl;
    std::cout << "  SPEED: " << cruisingSpeed << std::endl;
    std::cout << "  ROUTE: " << route << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    // 重量和平衡 (使用实际乘客数量)
    std::cout << "WEIGHT & BALANCE:" << std::endl;
    std::cout << "  - AIRCRAFT EMPTY WEIGHT: " << aircraft->getEmptyWeight() << " KG" << std::endl;
    
    // 计算燃油重量
    double fuelWeight = 0;
    if (distance > 0 && aircraft->getFuelCoefficient() > 0) {
        fuelWeight = FlightCalculator::calculateFuelRequired(distance, aircraft->getFuelCoefficient(), actualPassengerCount);
    }
    
    // 计算乘客/货物重量 (平均每位乘客100公斤,包括行李)
    double passengerCargoWeight = actualPassengerCount * 100.0;
    
    // 计算起飞重量
    double takeoffWeight = FlightCalculator::calculateTakeoffWeight(aircraft->getEmptyWeight(), fuelWeight, actualPassengerCount, 0);
    
    std::cout << "  - FUEL WEIGHT: " << std::fixed << std::setprecision(0) << fuelWeight << " KG" << std::endl;
    std::cout << "  - PASSENGER/CARGO WEIGHT: " << passengerCargoWeight << " KG (" << actualPassengerCount << " passengers)" << std::endl;
    std::cout << "  - ESTIMATED TAKEOFF WEIGHT: " << takeoffWeight << " KG" << std::endl;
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

    // 机场信息
    if (originAirport) {
        std::cout << "\nDEPARTURE AIRPORT INFORMATION:" << std::endl;
        std::cout << "  Airport: " << originAirport->getName() << std::endl;
        std::cout << "  ICAO: " << originAirport->getICAOCode() << std::endl;
        std::cout << "  Elevation: " << originAirport->getElevation() << " ft" << std::endl;
        std::cout << "  Primary Runway: " << originAirport->getPrimaryRunway() << std::endl;
        std::cout << "  Tower Frequency: " << originAirport->getTowerFreq() << " MHz" << std::endl;
        std::cout << "  Ground Frequency: " << originAirport->getGroundFreq() << " MHz" << std::endl;
        std::cout << "  ATIS Frequency: " << originAirport->getATISFreq() << " MHz" << std::endl;
    }
    
    if (destAirport) {
        std::cout << "\nARRIVAL AIRPORT INFORMATION:" << std::endl;
        std::cout << "  Airport: " << destAirport->getName() << std::endl;
        std::cout << "  ICAO: " << destAirport->getICAOCode() << std::endl;
        std::cout << "  Elevation: " << destAirport->getElevation() << " ft" << std::endl;
        std::cout << "  Primary Runway: " << destAirport->getPrimaryRunway() << std::endl;
        std::cout << "  Tower Frequency: " << destAirport->getTowerFreq() << " MHz" << std::endl;
        std::cout << "  Ground Frequency: " << destAirport->getGroundFreq() << " MHz" << std::endl;
        std::cout << "  ATIS Frequency: " << destAirport->getATISFreq() << " MHz" << std::endl;
    }
    std::cout << "--------------------------------------------------------" << std::endl;

    // 机组信息
    std::cout << "\nCREW ASSIGNMENT:" << std::endl;
    flight->viewCrew();
    std::cout << "--------------------------------------------------------" << std::endl;

    std::cout << "                 END OF FLIGHT PLAN" << std::endl;
    std::cout << "========================================================" << std::endl;
}
