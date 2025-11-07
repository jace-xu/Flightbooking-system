#include "DataLoader.h"
#include <iostream>
#include <algorithm>
#include <map>

// 去除字符串首尾空格和引号
std::string DataLoader::trim(const std::string& str) {
    if (str.empty()) return "";
    
    size_t start = str.find_first_not_of(" \t\r\n\"");
    if (start == std::string::npos) return "";
    
    size_t end = str.find_last_not_of(" \t\r\n\"");
    return str.substr(start, end - start + 1);
}

// 解析CSV行,支持带引号的字段
std::vector<std::string> DataLoader::parseCSVLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;
    
    for (size_t i = 0; i < line.length(); ++i) {
        char c = line[i];
        
        if (c == '"') {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes) {
            fields.push_back(trim(field));
            field.clear();
        }
        else {
            field += c;
        }
    }
    
    // 添加最后一个字段
    fields.push_back(trim(field));
    
    return fields;
}

// 查找飞机类型对应的索引
int DataLoader::findAircraftIndex(const std::string& aircraftType, const std::vector<Aircraft*>& aircrafts) {
    for (size_t i = 0; i < aircrafts.size(); ++i) {
        if (aircrafts[i]->getType() == aircraftType) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// 从CSV文件加载飞机数据
bool DataLoader::loadAircrafts(const std::string& filename, std::vector<Aircraft*>& aircrafts) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    // 跳过标题行
    std::getline(file, line);
    
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        // CSV格式: type,firstClassRows,businessClassRows,premiumEconomyRows,economyClassRows,seatsPerRow
        if (fields.size() >= 6) {
            std::string type = fields[0];
            int firstClassRows = std::stoi(fields[1]);
            int businessClassRows = std::stoi(fields[2]);
            int premiumEconomyRows = std::stoi(fields[3]);
            int economyClassRows = std::stoi(fields[4]);
            int seatsPerRow = std::stoi(fields[5]);
            
            aircrafts.push_back(new Aircraft(type, firstClassRows, businessClassRows, 
                                            premiumEconomyRows, economyClassRows, seatsPerRow));
            count++;
        }
    }
    
    file.close();
    std::cout << "Successfully loaded " << count << " aircraft models" << std::endl;
    return true;
}

// 从CSV文件加载航班数据
bool DataLoader::loadFlights(const std::string& filename, std::vector<Flight*>& flights, 
                             const std::vector<Aircraft*>& aircrafts) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    // 跳过标题行
    std::getline(file, line);
    
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        // CSV格式: flightNumber,origin,destination,departureTime,arrivalTime,aircraftType,route,cruisingAltitude,cruisingSpeed,estimatedFuel,alternateAirports
        if (fields.size() >= 6) {
            std::string flightNumber = fields[0];
            std::string origin = fields[1];
            std::string destination = fields[2];
            std::string departureTime = fields[3];
            std::string arrivalTime = fields[4];
            std::string aircraftType = fields[5];
            
            // 查找对应的飞机
            int aircraftIndex = findAircraftIndex(aircraftType, aircrafts);
            if (aircraftIndex != -1) {
                Flight* flight = new Flight(flightNumber, origin, destination, 
                                           departureTime, arrivalTime, aircrafts[aircraftIndex]);
                
                // 设置飞行计划信息(如果有)
                if (fields.size() >= 11) {
                    flight->setRoute(fields[6]);
                    flight->setCruisingAltitude(fields[7]);
                    flight->setCruisingSpeed(fields[8]);
                    flight->setEstimatedFuel(std::stod(fields[9]));
                    
                    // 解析备降机场(逗号分隔)
                    std::vector<std::string> alternates;
                    std::stringstream ss(fields[10]);
                    std::string airport;
                    while (std::getline(ss, airport, ',')) {
                        alternates.push_back(trim(airport));
                    }
                    flight->setAlternateAirports(alternates);
                }
                
                flights.push_back(flight);
                count++;
            } else {
                std::cerr << "Warning: Flight " << flightNumber << " uses aircraft type " 
                         << aircraftType << " which was not found" << std::endl;
            }
        }
    }
    
    file.close();
    std::cout << "Successfully loaded " << count << " flights" << std::endl;
    return true;
}

// 从CSV文件加载机组成员数据
bool DataLoader::loadCrewMembers(const std::string& filename, std::vector<Crew*>& crewMembers) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    // 跳过标题行
    std::getline(file, line);
    
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        // CSV格式: id,name,role,qualifications
        if (fields.size() >= 4) {
            std::string id = fields[0];
            std::string name = fields[1];
            std::string roleStr = fields[2];
            std::string qualificationsStr = fields[3];
            
            // 解析角色
            CrewRole role = (roleStr == "PILOT") ? CrewRole::PILOT : CrewRole::CABIN_CREW;
            
            // 创建机组成员
            Crew* crew = new Crew(id, name, role);
            
            // 解析并添加资质(用逗号分隔)
            std::stringstream ss(qualificationsStr);
            std::string qualification;
            while (std::getline(ss, qualification, ',')) {
                qualification = trim(qualification);
                if (!qualification.empty()) {
                    crew->addQualification(qualification);
                }
            }
            
            crewMembers.push_back(crew);
            count++;
        }
    }
    
    file.close();
    std::cout << "Successfully loaded " << count << " crew members" << std::endl;
    return true;
}

// 辅助函数:转义CSV字段(处理包含逗号的字段)
std::string DataLoader::escapeCSVField(const std::string& field) {
    // 如果字段包含逗号或引号,需要用引号包围
    if (field.find(',') != std::string::npos || field.find('"') != std::string::npos) {
        std::string escaped = "\"";
        for (char c : field) {
            if (c == '"') {
                escaped += "\"\""; // 双引号转义
            } else {
                escaped += c;
            }
        }
        escaped += "\"";
        return escaped;
    }
    return field;
}

// 保存飞机数据到CSV文件
bool DataLoader::saveAircrafts(const std::string& filename, const std::vector<Aircraft*>& aircrafts) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // 写入标题行
    file << "type,firstClassRows,businessClassRows,premiumEconomyRows,economyClassRows,seatsPerRow\n";
    
    // 写入每个飞机型号
    for (const auto& aircraft : aircrafts) {
        file << aircraft->getType() << ","
             << aircraft->getFirstClassRows() << ","
             << aircraft->getBusinessClassRows() << ","
             << aircraft->getPremiumEconomyRows() << ","
             << aircraft->getEconomyClassRows() << ","
             << aircraft->getSeatsPerRow() << "\n";
    }
    
    file.close();
    std::cout << "Successfully saved " << aircrafts.size() << " aircraft models to " << filename << std::endl;
    return true;
}

// 保存航班数据到CSV文件
bool DataLoader::saveFlights(const std::string& filename, const std::vector<Flight*>& flights) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // 写入标题行
    file << "flightNumber,origin,destination,departureTime,arrivalTime,aircraftType,route,cruisingAltitude,cruisingSpeed,estimatedFuel,alternateAirports\n";
    
    // 写入每个航班
    for (const auto& flight : flights) {
        file << flight->getFlightNumber() << ","
             << flight->getOrigin() << ","
             << flight->getDestination() << ","
             << flight->getDepartureTime() << ","
             << flight->getArrivalTime() << ","
             << flight->getAircraft()->getType() << ","
             << escapeCSVField(flight->getRoute()) << ","
             << flight->getCruisingAltitude() << ","
             << flight->getCruisingSpeed() << ","
             << flight->getEstimatedFuel() << ",";
        
        // 备降机场(逗号分隔)
        file << "\"";
        const auto& alternates = flight->getAlternateAirports();
        for (size_t i = 0; i < alternates.size(); ++i) {
            file << alternates[i];
            if (i < alternates.size() - 1) file << ",";
        }
        file << "\"\n";
    }
    
    file.close();
    std::cout << "Successfully saved " << flights.size() << " flights to " << filename << std::endl;
    return true;
}

// 保存机组成员数据到CSV文件
bool DataLoader::saveCrewMembers(const std::string& filename, const std::vector<Crew*>& crewMembers) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // 写入标题行
    file << "id,name,role,qualifications\n";
    
    // 写入每个机组成员
    for (const auto& crew : crewMembers) {
        file << crew->getId() << ","
             << crew->getName() << ","
             << (crew->getRole() == CrewRole::PILOT ? "PILOT" : "CABIN_CREW") << ",";
        
        // 写入资质列表
        const auto& qualifications = crew->getQualifications();
        if (qualifications.empty()) {
            file << "\n";
        } else {
            // 如果有多个资质,用引号包围并用逗号分隔
            file << "\"";
            for (size_t i = 0; i < qualifications.size(); ++i) {
                file << qualifications[i];
                if (i < qualifications.size() - 1) {
                    file << ",";
                }
            }
            file << "\"\n";
        }
    }
    
    file.close();
    std::cout << "Successfully saved " << crewMembers.size() << " crew members to " << filename << std::endl;
    return true;
}

// 从CSV文件加载乘客数据
bool DataLoader::loadPassengers(const std::string& filename, std::vector<Passenger*>& passengers) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    // 跳过标题行
    std::getline(file, line);
    
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        // CSV格式: passportNumber,name,loyaltyStatus
        if (fields.size() >= 3) {
            std::string passportNumber = fields[0];
            std::string name = fields[1];
            std::string loyaltyStr = fields[2];
            
            LoyaltyStatus loyaltyStatus = LoyaltyStatus::NONE;
            if (loyaltyStr == "SILVER") loyaltyStatus = LoyaltyStatus::SILVER;
            else if (loyaltyStr == "GOLD") loyaltyStatus = LoyaltyStatus::GOLD;
            else if (loyaltyStr == "PLATINUM") loyaltyStatus = LoyaltyStatus::PLATINUM;
            
            passengers.push_back(new Passenger(name, passportNumber, loyaltyStatus));
            count++;
        }
    }
    
    file.close();
    std::cout << "Successfully loaded " << count << " passengers" << std::endl;
    return true;
}

// 从CSV文件加载预订数据
bool DataLoader::loadReservations(const std::string& filename, std::vector<Reservation*>& reservations,
                                 const std::vector<Passenger*>& passengers, const std::vector<Flight*>& flights) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    
    // 创建查找映射
    std::map<std::string, Passenger*> passengerMap;
    for (auto* p : passengers) {
        passengerMap[p->getPassportNumber()] = p;
    }
    
    std::map<std::string, Flight*> flightMap;
    for (auto* f : flights) {
        flightMap[f->getFlightNumber()] = f;
    }
    
    std::string line;
    // 跳过标题行
    std::getline(file, line);
    
    int count = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<std::string> fields = parseCSVLine(line);
        
        // CSV格式: reservationNumber,passportNumber,flightNumber,seatRow,seatCol,status
        if (fields.size() >= 6) {
            std::string reservationNumber = fields[0];
            std::string passportNumber = fields[1];
            std::string flightNumber = fields[2];
            int seatRow = std::stoi(fields[3]);
            char seatCol = fields[4][0];
            std::string statusStr = fields[5];
            
            // 查找乘客和航班
            auto passengerIt = passengerMap.find(passportNumber);
            auto flightIt = flightMap.find(flightNumber);
            
            if (passengerIt != passengerMap.end() && flightIt != flightMap.end()) {
                Passenger* passenger = passengerIt->second;
                Flight* flight = flightIt->second;
                Seat* seat = flight->getAircraft()->getSeat(seatRow, seatCol);
                
                if (seat) {
                    Reservation* reservation = new Reservation(reservationNumber, passenger, flight, seat);
                    
                    // 设置状态
                    if (statusStr == "CONFIRMED") reservation->confirm();
                    else if (statusStr == "CANCELLED") reservation->cancel();
                    else if (statusStr == "WAITLISTED") reservation->waitlist();
                    
                    // 预订座位
                    if (statusStr == "CONFIRMED" || statusStr == "PENDING") {
                        flight->getAircraft()->bookSeat(seatRow, seatCol);
                    }
                    
                    reservations.push_back(reservation);
                    count++;
                }
            }
        }
    }
    
    file.close();
    std::cout << "Successfully loaded " << count << " reservations" << std::endl;
    return true;
}

// 保存乘客数据到CSV文件
bool DataLoader::savePassengers(const std::string& filename, const std::vector<Passenger*>& passengers) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // 写入标题行
    file << "passportNumber,name,loyaltyStatus\n";
    
    // 写入每个乘客
    for (const auto& passenger : passengers) {
        std::string loyaltyStr = "NONE";
        switch (passenger->getLoyaltyStatus()) {
            case LoyaltyStatus::SILVER: loyaltyStr = "SILVER"; break;
            case LoyaltyStatus::GOLD: loyaltyStr = "GOLD"; break;
            case LoyaltyStatus::PLATINUM: loyaltyStr = "PLATINUM"; break;
            default: break;
        }
        
        file << passenger->getPassportNumber() << ","
             << passenger->getName() << ","
             << loyaltyStr << "\n";
    }
    
    file.close();
    std::cout << "Successfully saved " << passengers.size() << " passengers to " << filename << std::endl;
    return true;
}

// 保存预订数据到CSV文件
bool DataLoader::saveReservations(const std::string& filename, const std::vector<Reservation*>& reservations) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file for writing: " << filename << std::endl;
        return false;
    }
    
    // 写入标题行
    file << "reservationNumber,passportNumber,flightNumber,seatRow,seatCol,status\n";
    
    // 写入每个预订
    for (const auto& reservation : reservations) {
        std::string statusStr = "PENDING";
        switch (reservation->getStatus()) {
            case ReservationStatus::CONFIRMED: statusStr = "CONFIRMED"; break;
            case ReservationStatus::CANCELLED: statusStr = "CANCELLED"; break;
            case ReservationStatus::WAITLISTED: statusStr = "WAITLISTED"; break;
            default: break;
        }
        
        file << reservation->getReservationNumber() << ","
             << reservation->getPassenger()->getPassportNumber() << ","
             << reservation->getFlight()->getFlightNumber() << ","
             << reservation->getSeat()->getRow() << ","
             << reservation->getSeat()->getCol() << ","
             << statusStr << "\n";
    }
    
    file.close();
    std::cout << "Successfully saved " << reservations.size() << " reservations to " << filename << std::endl;
    return true;
}

