#include "AirlineReservationSystem.h"
#include <iostream>
#include <algorithm>
#include <map>
#include <queue>
#include <random>
#include <sstream>

// 构造函数
AirlineReservationSystem::AirlineReservationSystem() : passengerTree(nullptr) {
    initializeData();
}

// 析构函数
AirlineReservationSystem::~AirlineReservationSystem() {
    // 释放内存
    for (auto aircraft : aircrafts) delete aircraft;
    for (auto flight : flights) delete flight;
    for (auto const& [key, val] : reservations) delete val;
    // 释放乘客树
    // (这里需要一个辅助函数来递归删除树节点)
}

// 初始化数据
void AirlineReservationSystem::initializeData() {
    // 创建飞机型号
    aircrafts.push_back(new Aircraft("Boeing 737", 4, 8, 20, 6));
    aircrafts.push_back(new Aircraft("Airbus A320", 0, 12, 24, 6));
    aircrafts.push_back(new Aircraft("Boeing 777", 8, 16, 30, 9));

    // 创建航班
    flights.push_back(new Flight("CA101", "Beijing", "Shanghai", "08:00", "10:00", aircrafts[0]));
    flights.push_back(new Flight("MU5102", "Shanghai", "Guangzhou", "12:00", "14:30", aircrafts[1]));
    flights.push_back(new Flight("CZ303", "Guangzhou", "Chengdu", "15:00", "17:00", aircrafts[0]));
    flights.push_back(new Flight("CA404", "Chengdu", "Beijing", "19:00", "21:30", aircrafts[2]));
    flights.push_back(new Flight("MU205", "Beijing", "Xi'an", "09:00", "11:00", aircrafts[1]));
    flights.push_back(new Flight("CZ606", "Xi'an", "Guangzhou", "13:00", "15:30", aircrafts[0]));

    // 构建航班图
    for (const auto& flight : flights) {
        flightGraph[flight->getOrigin()].push_back(flight);
    }
}

// 运行系统
void AirlineReservationSystem::run() {
    int choice;
    do {
        showMainMenu();
        std::cin >> choice;
        switch (choice) {
            case 1:
                if (passengerLogin()) {
                    showPassengerMenu();
                }
                break;
            case 2:
                if (adminLogin()) {
                    showAdminMenu();
                }
                break;
            case 0:
                std::cout << "Thank you for using the airline reservation system. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);
}

// 主菜单
void AirlineReservationSystem::showMainMenu() {
    std::cout << "\n--- Welcome to the Airline Reservation System ---" << std::endl;
    std::cout << "1. Passenger System" << std::endl;
    std::cout << "2. Administrator System" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

// 乘客菜单
void AirlineReservationSystem::showPassengerMenu() {
    int choice;
    do {
        std::cout << "\n--- Passenger Menu ---" << std::endl;
        std::cout << "1. Book a ticket" << std::endl;
        std::cout << "2. Cancel a reservation" << std::endl;
        std::cout << "3. Confirm a reservation" << std::endl;
        std::cout << "4. Change a reservation" << std::endl;
        std::cout << "5. Search for flights" << std::endl;
        std::cout << "6. View my reservations" << std::endl;
        std::cout << "0. Back to Main Menu" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        switch (choice) {
            case 1: bookTicket(); break;
            case 2: cancelReservation(); break;
            case 3: confirmReservation(); break;
            case 4: changeReservation(); break;
            case 5: searchFlights(); break;
            case 6: viewMyReservations(); break;
            case 0: break;
            default: std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);
}

// 管理员菜单
void AirlineReservationSystem::showAdminMenu() {
    int choice;
    do {
        std::cout << "\n--- Administrator Menu ---" << std::endl;
        std::cout << "1. Manage aircrafts" << std::endl;
        std::cout << "2. Manage flights" << std::endl;
        std::cout << "3. View passenger list" << std::endl;
        std::cout << "4. View flight status" << std::endl;
        std::cout << "0. Back to Main Menu" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        switch (choice) {
            case 1: manageAircrafts(); break;
            case 2: manageFlights(); break;
            case 3: viewPassengerList(); break;
            case 4: viewFlightStatus(); break;
            case 0: break;
            default: std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);
}

// 乘客登录
bool AirlineReservationSystem::passengerLogin() {
    std::string passportNumber;
    std::cout << "Enter your passport number: ";
    std::cin >> passportNumber;
    // 简化处理，如果乘客不存在则创建新乘客
    if (findPassenger(passportNumber) == nullptr) {
        std::string name;
        std::cout << "Passenger not found. Please enter your name to register: ";
        std::cin >> name;
        addPassenger(new Passenger(name, passportNumber));
        std::cout << "Registration successful. Welcome, " << name << "!" << std::endl;
    }
    // 在真实系统中，这里应该有更复杂的验证逻辑
    return true;
}

// 管理员登录
bool AirlineReservationSystem::adminLogin() {
    std::string username, password;
    std::cout << "Enter administrator username: ";
    std::cin >> username;
    std::cout << "Enter administrator password: ";
    std::cin >> password;
    // 简化处理，硬编码管理员账号密码
    if (username == "admin" && password == "admin123") {
        std::cout << "Administrator login successful." << std::endl;
        return true;
    } else {
        std::cout << "Invalid username or password." << std::endl;
        return false;
    }
}

// 预订机票
void AirlineReservationSystem::bookTicket() {
    std::string origin, destination;
    std::cout << "Enter origin: ";
    std::cin >> origin;
    std::cout << "Enter destination: ";
    std::cin >> destination;

    // 查找直飞航班
    std::vector<Flight*> directFlights;
    for (const auto& flight : flights) {
        if (flight->getOrigin() == origin && flight->getDestination() == destination) {
            directFlights.push_back(flight);
        }
    }

    if (!directFlights.empty()) {
        std::cout << "Direct flights found:" << std::endl;
        for (size_t i = 0; i < directFlights.size(); ++i) {
            std::cout << i + 1 << ". " << directFlights[i]->getFlightNumber() << " " << directFlights[i]->getOrigin() << " -> " << directFlights[i]->getDestination() << std::endl;
        }
        // ... 选择航班并预订的逻辑 ...
    } else {
        std::cout << "No direct flights found. Searching for connecting flights..." << std::endl;
        auto connectingRoutes = findConnectingFlights(origin, destination);
        if (!connectingRoutes.empty()) {
            std::cout << "Connecting flights found:" << std::endl;
            for (size_t i = 0; i < connectingRoutes.size(); ++i) {
                std::cout << "Route " << i + 1 << ": ";
                for (const auto& flight : connectingRoutes[i]) {
                    std::cout << flight->getFlightNumber() << " (" << flight->getOrigin() << " -> " << flight->getDestination() << ") ";
                }
                std::cout << std::endl;
            }
            // ... 选择航线并预订的逻辑 ...
        } else {
            std::cout << "No connecting flights found." << std::endl;
        }
    }
}

// 取消预订
void AirlineReservationSystem::cancelReservation() {
    std::string reservationNumber;
    std::cout << "Enter your reservation number to cancel: ";
    std::cin >> reservationNumber;

    auto it = reservations.find(reservationNumber);
    if (it != reservations.end()) {
        Reservation* reservation = it->second;
        reservation->getSeat()->unbook();
        reservation->cancel();
        std::cout << "Reservation " << reservationNumber << " has been cancelled." << std::endl;
        // 检查候补名单
        // ...
    } else {
        std::cout << "Reservation not found." << std::endl;
    }
}

// 确认预订 (出票)
void AirlineReservationSystem::confirmReservation() {
    std::string reservationNumber;
    std::cout << "Enter your reservation number to confirm: ";
    std::cin >> reservationNumber;

    auto it = reservations.find(reservationNumber);
    if (it != reservations.end()) {
        Reservation* reservation = it->second;
        if (reservation->getStatus() == ReservationStatus::PENDING) {
            reservation->confirm();
            std::cout << "Reservation " << reservationNumber << " has been confirmed." << std::endl;
        } else {
            std::cout << "This reservation cannot be confirmed (current status: " << (int)reservation->getStatus() << ")." << std::endl;
        }
    } else {
        std::cout << "Reservation not found." << std::endl;
    }
}

// 更改预订
void AirlineReservationSystem::changeReservation() {
    std::cout << "Function not implemented yet." << std::endl;
}

// 搜索航班
void AirlineReservationSystem::searchFlights() {
    std::cout << "\n--- All Flights ---" << std::endl;
    for (const auto& flight : flights) {
        std::cout << flight->getFlightNumber() << " | "
                  << flight->getOrigin() << " -> " << flight->getDestination() << " | "
                  << flight->getDepartureTime() << " - " << flight->getArrivalTime() << " | "
                  << flight->getAircraft()->getType() << std::endl;
    }
}

// 查看我的预订
void AirlineReservationSystem::viewMyReservations() {
    std::string passportNumber;
    std::cout << "Enter your passport number: ";
    std::cin >> passportNumber;

    std::cout << "\n--- My Reservations ---" << std::endl;
    bool found = false;
    for (const auto& [key, reservation] : reservations) {
        if (reservation->getPassenger()->getPassportNumber() == passportNumber) {
            std::cout << "Reservation Number: " << reservation->getReservationNumber() << std::endl;
            std::cout << "Flight: " << reservation->getFlight()->getFlightNumber() << std::endl;
            std::cout << "Seat: " << reservation->getSeat()->getRow() << reservation->getSeat()->getCol() << std::endl;
            std::cout << "Status: " << (int)reservation->getStatus() << std::endl;
            std::cout << "---------------------" << std::endl;
            found = true;
        }
    }
    if (!found) {
        std::cout << "No reservations found for this passenger." << std::endl;
    }
}

// 管理飞机
void AirlineReservationSystem::manageAircrafts() {
    std::cout << "\n--- Aircraft Management ---" << std::endl;
    for (const auto& aircraft : aircrafts) {
        std::cout << "- " << aircraft->getType() << std::endl;
    }
    // 可以添加增删改飞机的逻辑
}

// 管理航班
void AirlineReservationSystem::manageFlights() {
    std::cout << "\n--- Flight Management ---" << std::endl;
    searchFlights();
    // 可以添加增删改航班的逻辑
}

// 查看乘客列表
void AirlineReservationSystem::viewPassengerList() {
    std::cout << "\n--- All Passengers ---" << std::endl;
    displayPassengers(passengerTree);
}

// 查看航班状态
void AirlineReservationSystem::viewFlightStatus() {
    std::string flightNumber;
    std::cout << "Enter flight number: ";
    std::cin >> flightNumber;

    Flight* flight = findFlight(flightNumber);
    if (flight) {
        flight->getAircraft()->displaySeatMap();
    } else {
        std::cout << "Flight not found." << std::endl;
    }
}

// 查找航班
Flight* AirlineReservationSystem::findFlight(const std::string& flightNumber) {
    for (auto& flight : flights) {
        if (flight->getFlightNumber() == flightNumber) {
            return flight;
        }
    }
    return nullptr;
}

// 查找乘客
Passenger* AirlineReservationSystem::findPassenger(const std::string& passportNumber) {
    // 遍历树来查找乘客
    PassengerNode* current = passengerTree;
    while (current != nullptr) {
        if (passportNumber == current->passenger->getPassportNumber()) {
            return current->passenger;
        } else if (passportNumber < current->passenger->getPassportNumber()) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
}

// 添加乘客 (插入到树中)
void AirlineReservationSystem::addPassenger(Passenger* passenger) {
    PassengerNode* newNode = new PassengerNode(passenger);
    if (passengerTree == nullptr) {
        passengerTree = newNode;
        return;
    }
    PassengerNode* current = passengerTree;
    while (true) {
        if (passenger->getPassportNumber() < current->passenger->getPassportNumber()) {
            if (current->left == nullptr) {
                current->left = newNode;
                return;
            }
            current = current->left;
        } else {
            if (current->right == nullptr) {
                current->right = newNode;
                return;
            }
            current = current->right;
        }
    }
}

// 显示乘客 (中序遍历)
void AirlineReservationSystem::displayPassengers(PassengerNode* node) {
    if (node == nullptr) return;
    displayPassengers(node->left);
    std::cout << "Name: " << node->passenger->getName() << ", Passport: " << node->passenger->getPassportNumber() << std::endl;
    displayPassengers(node->right);
}

// 查找转机航班 (BFS/DFS)
std::vector<std::vector<Flight*>> AirlineReservationSystem::findConnectingFlights(const std::string& origin, const std::string& destination) {
    std::vector<std::vector<Flight*>> result;
    std::map<std::string, bool> visited;
    std::vector<Flight*> path;

    // 使用BFS来寻找所有可能的路径
    std::queue<std::pair<std::string, std::vector<Flight*>>> q;
    q.push({origin, {}});

    while (!q.empty()) {
        std::string currentCity = q.front().first;
        std::vector<Flight*> currentPath = q.front().second;
        q.pop();

        if (currentCity == destination) {
            result.push_back(currentPath);
            continue;
        }

        if (flightGraph.count(currentCity)) {
            for (Flight* flight : flightGraph[currentCity]) {
                // 避免环路
                bool cityInPath = false;
                for(const auto& p_flight : currentPath){
                    if(p_flight->getDestination() == flight->getDestination()){
                        cityInPath = true;
                        break;
                    }
                }
                if(!cityInPath){
                    std::vector<Flight*> newPath = currentPath;
                    newPath.push_back(flight);
                    q.push({flight->getDestination(), newPath});
                }
            }
        }
    }

    return result;
}


// 获取常旅客优先级
int AirlineReservationSystem::getLoyaltyPriority(LoyaltyStatus status) {
    switch (status) {
        case LoyaltyStatus::PLATINUM: return 4;
        case LoyaltyStatus::GOLD: return 3;
        case LoyaltyStatus::SILVER: return 2;
        case LoyaltyStatus::NONE: return 1;
        default: return 0;
    }
}

// 生成唯一的预订号
std::string AirlineReservationSystem::generateReservationNumber() {
    std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<> distribution(0, chars.size() - 1);
    std::stringstream ss;
    for (int i = 0; i < 6; ++i) {
        ss << chars[distribution(generator)];
    }
    return ss.str();
}
