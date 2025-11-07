#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "Aircraft.h"
#include "Flight.h"
#include "Crew.h"

// 简单的JSON数据加载器类
class DataLoader {
public:
    // 从JSON文件加载飞机数据
    static bool loadAircrafts(const std::string& filename, std::vector<Aircraft*>& aircrafts);
    
    // 从JSON文件加载航班数据
    static bool loadFlights(const std::string& filename, std::vector<Flight*>& flights, const std::vector<Aircraft*>& aircrafts);
    
    // 从JSON文件加载机组成员数据
    static bool loadCrewMembers(const std::string& filename, std::vector<Crew*>& crewMembers);

private:
    // 辅助函数:去除字符串首尾空格
    static std::string trim(const std::string& str);
    
    // 辅助函数:提取JSON字符串值
    static std::string extractStringValue(const std::string& line);
    
    // 辅助函数:提取JSON整数值
    static int extractIntValue(const std::string& line);
    
    // 辅助函数:查找飞机索引
    static int findAircraftIndex(const std::string& aircraftType, const std::vector<Aircraft*>& aircrafts);
};

#endif // DATA_LOADER_H
