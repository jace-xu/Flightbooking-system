#include "Aircraft.h"
#include <iostream>

// 构造函数
Aircraft::Aircraft(const std::string& type, int firstClassRows, int businessClassRows, int economyClassRows, int seatsPerRow)
    : type(type), firstClassRows(firstClassRows), businessClassRows(businessClassRows), economyClassRows(economyClassRows), seatsPerRow(seatsPerRow) {
    // 初始化座位
    int totalRows = firstClassRows + businessClassRows + economyClassRows;
    for (int i = 0; i < totalRows; ++i) {
        std::vector<Seat> rowSeats;
        SeatType seatType;
        if (i < firstClassRows) {
            seatType = SeatType::FIRST_CLASS;
        } else if (i < firstClassRows + businessClassRows) {
            seatType = SeatType::BUSINESS_CLASS;
        } else {
            seatType = SeatType::ECONOMY_CLASS;
        }
        for (int j = 0; j < seatsPerRow; ++j) {
            rowSeats.emplace_back(i + 1, 'A' + j, seatType);
        }
        seats.push_back(rowSeats);
    }
}

// 获取飞机型号
std::string Aircraft::getType() const {
    return type;
}

// 显示座位图
void Aircraft::displaySeatMap() const {
    std::cout << "Seat Map for " << type << std::endl;
    // 打印列号
    std::cout << "   ";
    for (int j = 0; j < seatsPerRow; ++j) {
        std::cout << (char)('A' + j) << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < seats.size(); ++i) {
        std::cout << i + 1 << "  ";
        for (const auto& seat : seats[i]) {
            if (seat.isBooked()) {
                std::cout << "X ";
            } else {
                std::cout << "O ";
            }
        }
        std::cout << std::endl;
    }
}

// 预订座位
bool Aircraft::bookSeat(int row, char col) {
    if (row > 0 && row <= seats.size() && col >= 'A' && col < 'A' + seatsPerRow) {
        Seat* seat = getSeat(row, col);
        if (seat && !seat->isBooked()) {
            seat->book();
            return true;
        }
    }
    return false;
}

// 取消预订座位
bool Aircraft::unbookSeat(int row, char col) {
    if (row > 0 && row <= seats.size() && col >= 'A' && col < 'A' + seatsPerRow) {
        Seat* seat = getSeat(row, col);
        if (seat && seat->isBooked()) {
            seat->unbook();
            return true;
        }
    }
    return false;
}

// 获取座位
Seat* Aircraft::getSeat(int row, char col) {
    if (row > 0 && row <= seats.size() && col >= 'A' && col < 'A' + seatsPerRow) {
        return &seats[row - 1][col - 'A'];
    }
    return nullptr;
}

// 获取总座位数
int Aircraft::getTotalSeats() const {
    return (firstClassRows + businessClassRows + economyClassRows) * seatsPerRow;
}

// 按类型获取座位数
int Aircraft::getSeatCountByType(SeatType type) const {
    switch (type) {
        case SeatType::FIRST_CLASS:
            return firstClassRows * seatsPerRow;
        case SeatType::BUSINESS_CLASS:
            return businessClassRows * seatsPerRow;
        case SeatType::ECONOMY_CLASS:
            return economyClassRows * seatsPerRow;
        default:
            return 0;
    }
}
