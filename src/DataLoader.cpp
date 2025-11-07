#include "DataLoader.h"
#include <iostream>
#include <algorithm>

// 去除字符串首尾空格和引号
std::string DataLoader::trim(const std::string& str) {
    std::string result = str;
    // 去除首尾空格
    size_t start = result.find_first_not_of(" \t\r\n\"");
    size_t end = result.find_last_not_of(" \t\r\n\",");
    
    if (start == std::string::npos) return "";
    return result.substr(start, end - start + 1);
}

// 提取JSON字符串值 (例如: "type": "A320" -> A320)
std::string DataLoader::extractStringValue(const std::string& line) {
    size_t colonPos = line.find(':');
    if (colonPos == std::string::npos) return "";
    
    std::string value = line.substr(colonPos + 1);
    value = trim(value);
    
    // 移除引号
    if (!value.empty() && value.front() == '"') value.erase(0, 1);
    if (!value.empty() && value.back() == '"') value.pop_back();
    
    return value;
}

// 提取JSON整数值 (例如: "firstClassRows": 8 -> 8)
int DataLoader::extractIntValue(const std::string& line) {
    size_t colonPos = line.find(':');
    if (colonPos == std::string::npos) return 0;
    
    std::string value = line.substr(colonPos + 1);
    value = trim(value);
    
    return std::stoi(value);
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

// 从JSON文件加载飞机数据
bool DataLoader::loadAircrafts(const std::string& filename, std::vector<Aircraft*>& aircrafts) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    std::string currentType;
    int firstClassRows = 0, businessClassRows = 0, premiumEconomyRows = 0, economyClassRows = 0, seatsPerRow = 0;
    bool inAircraft = false;
    
    while (std::getline(file, line)) {
        line = trim(line);
        
        if (line.find("\"type\"") != std::string::npos) {
            currentType = extractStringValue(line);
            inAircraft = true;
        }
        else if (inAircraft && line.find("\"firstClassRows\"") != std::string::npos) {
            firstClassRows = extractIntValue(line);
        }
        else if (inAircraft && line.find("\"businessClassRows\"") != std::string::npos) {
            businessClassRows = extractIntValue(line);
        }
        else if (inAircraft && line.find("\"premiumEconomyRows\"") != std::string::npos) {
            premiumEconomyRows = extractIntValue(line);
        }
        else if (inAircraft && line.find("\"economyClassRows\"") != std::string::npos) {
            economyClassRows = extractIntValue(line);
        }
        else if (inAircraft && line.find("\"seatsPerRow\"") != std::string::npos) {
            seatsPerRow = extractIntValue(line);
            
            // 创建飞机对象
            aircrafts.push_back(new Aircraft(currentType, firstClassRows, businessClassRows, 
                                            premiumEconomyRows, economyClassRows, seatsPerRow));
            inAircraft = false;
        }
    }
    
    file.close();
    std::cout << "成功加载 " << aircrafts.size() << " 个飞机型号" << std::endl;
    return true;
}

// 从JSON文件加载航班数据
bool DataLoader::loadFlights(const std::string& filename, std::vector<Flight*>& flights, 
                             const std::vector<Aircraft*>& aircrafts) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    std::string flightNumber, origin, destination, departureTime, arrivalTime, aircraftType;
    bool inFlight = false;
    
    while (std::getline(file, line)) {
        line = trim(line);
        
        if (line.find("\"flightNumber\"") != std::string::npos) {
            flightNumber = extractStringValue(line);
            inFlight = true;
        }
        else if (inFlight && line.find("\"origin\"") != std::string::npos) {
            origin = extractStringValue(line);
        }
        else if (inFlight && line.find("\"destination\"") != std::string::npos) {
            destination = extractStringValue(line);
        }
        else if (inFlight && line.find("\"departureTime\"") != std::string::npos) {
            departureTime = extractStringValue(line);
        }
        else if (inFlight && line.find("\"arrivalTime\"") != std::string::npos) {
            arrivalTime = extractStringValue(line);
        }
        else if (inFlight && line.find("\"aircraftType\"") != std::string::npos) {
            aircraftType = extractStringValue(line);
            
            // 查找对应的飞机
            int aircraftIndex = findAircraftIndex(aircraftType, aircrafts);
            if (aircraftIndex != -1) {
                flights.push_back(new Flight(flightNumber, origin, destination, 
                                            departureTime, arrivalTime, aircrafts[aircraftIndex]));
            } else {
                std::cerr << "警告: 航班 " << flightNumber << " 使用的飞机型号 " 
                         << aircraftType << " 未找到" << std::endl;
            }
            inFlight = false;
        }
    }
    
    file.close();
    std::cout << "成功加载 " << flights.size() << " 个航班" << std::endl;
    return true;
}

// 从JSON文件加载机组成员数据
bool DataLoader::loadCrewMembers(const std::string& filename, std::vector<Crew*>& crewMembers) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return false;
    }
    
    std::string line;
    std::string id, name, role;
    std::vector<std::string> qualifications;
    bool inCrew = false;
    bool inQualifications = false;
    
    while (std::getline(file, line)) {
        line = trim(line);
        
        if (line.find("\"id\"") != std::string::npos) {
            id = extractStringValue(line);
            inCrew = true;
            qualifications.clear();
        }
        else if (inCrew && line.find("\"name\"") != std::string::npos) {
            name = extractStringValue(line);
        }
        else if (inCrew && line.find("\"role\"") != std::string::npos) {
            role = extractStringValue(line);
        }
        else if (inCrew && line.find("\"qualifications\"") != std::string::npos) {
            inQualifications = true;
        }
        else if (inQualifications && line.find("\"") != std::string::npos && line.find("]") == std::string::npos) {
            // 提取资质
            std::string qual = trim(line);
            qualifications.push_back(qual);
        }
        else if (inQualifications && line.find("]") != std::string::npos) {
            inQualifications = false;
            
            // 创建机组成员
            CrewRole crewRole = (role == "PILOT") ? CrewRole::PILOT : CrewRole::CABIN_CREW;
            Crew* crew = new Crew(id, name, crewRole);
            
            // 添加资质
            for (const auto& qual : qualifications) {
                crew->addQualification(qual);
            }
            
            crewMembers.push_back(crew);
            inCrew = false;
        }
    }
    
    file.close();
    std::cout << "成功加载 " << crewMembers.size() << " 名机组成员" << std::endl;
    return true;
}
