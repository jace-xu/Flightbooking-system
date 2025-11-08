#include "AirlineReservationSystem.h"
#include "FlightPlan.h"
#include "AirlineData.h"
#include "DataLoader.h"
#include <iostream>
#include <algorithm>
#include <map>
#include <queue>
#include <random>
#include <sstream>
#include <iomanip>

// 构造函数
AirlineReservationSystem::AirlineReservationSystem() : passengerTree(nullptr) {
    initializeData();
}

// 析构函数
AirlineReservationSystem::~AirlineReservationSystem() {
    // 释放内存
    for (auto aircraft : aircrafts) delete aircraft;
    for (auto flight : flights) delete flight;
    for (auto crew : crewMembers) delete crew;
    for (auto const& [key, val] : reservations) delete val;
    // 释放乘客树
    // (这里需要一个辅助函数来递归删除树节点)
}

// 初始化数据
void AirlineReservationSystem::initializeData() {
    // 首先加载机场数据
    DataLoader::loadAirports("data/airports.csv", airports);
    
    // 使用 AirlineData 类初始化所有数据
    AirlineData::initializeAircrafts(aircrafts);
    
    // 为每种飞机设置性能参数(空重、燃油系数、巡航速度)
    for (auto* aircraft : aircrafts) {
        std::string type = aircraft->getType();
        
        // 根据飞机型号设置合理的性能参数
        if (type.find("A380") != std::string::npos) {
            aircraft->setEmptyWeight(276800);  // kg
            aircraft->setFuelCoefficient(16.5); // kg/km
            aircraft->setCruiseSpeed(900);      // km/h
        } else if (type.find("A350-1000") != std::string::npos) {
            aircraft->setEmptyWeight(193000);
            aircraft->setFuelCoefficient(11.8);
            aircraft->setCruiseSpeed(910);
        } else if (type.find("A350-900") != std::string::npos) {
            aircraft->setEmptyWeight(155200);
            aircraft->setFuelCoefficient(10.2);
            aircraft->setCruiseSpeed(910);
        } else if (type.find("A330-900") != std::string::npos) {
            aircraft->setEmptyWeight(132000);
            aircraft->setFuelCoefficient(9.8);
            aircraft->setCruiseSpeed(870);
        } else if (type.find("A330-300") != std::string::npos) {
            aircraft->setEmptyWeight(124500);
            aircraft->setFuelCoefficient(9.5);
            aircraft->setCruiseSpeed(870);
        } else if (type.find("A330-200") != std::string::npos) {
            aircraft->setEmptyWeight(120000);
            aircraft->setFuelCoefficient(9.2);
            aircraft->setCruiseSpeed(870);
        } else if (type.find("A321XLR") != std::string::npos) {
            aircraft->setEmptyWeight(50300);
            aircraft->setFuelCoefficient(4.2);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A321LR") != std::string::npos) {
            aircraft->setEmptyWeight(48500);
            aircraft->setFuelCoefficient(4.0);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A321neo") != std::string::npos) {
            aircraft->setEmptyWeight(48000);
            aircraft->setFuelCoefficient(3.8);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A321") != std::string::npos) {
            aircraft->setEmptyWeight(47900);
            aircraft->setFuelCoefficient(3.9);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A320neo") != std::string::npos) {
            aircraft->setEmptyWeight(42400);
            aircraft->setFuelCoefficient(3.5);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A320") != std::string::npos) {
            aircraft->setEmptyWeight(42600);
            aircraft->setFuelCoefficient(3.6);
            aircraft->setCruiseSpeed(840);
        } else if (type.find("A319") != std::string::npos) {
            aircraft->setEmptyWeight(40800);
            aircraft->setFuelCoefficient(3.4);
            aircraft->setCruiseSpeed(830);
        } else if (type.find("B787-10") != std::string::npos) {
            aircraft->setEmptyWeight(135800);
            aircraft->setFuelCoefficient(10.5);
            aircraft->setCruiseSpeed(903);
        } else if (type.find("B787-9") != std::string::npos) {
            aircraft->setEmptyWeight(129000);
            aircraft->setFuelCoefficient(9.8);
            aircraft->setCruiseSpeed(903);
        } else if (type.find("B787-8") != std::string::npos) {
            aircraft->setEmptyWeight(119950);
            aircraft->setFuelCoefficient(9.2);
            aircraft->setCruiseSpeed(903);
        } else if (type.find("B777-300ER") != std::string::npos) {
            aircraft->setEmptyWeight(167800);
            aircraft->setFuelCoefficient(12.5);
            aircraft->setCruiseSpeed(890);
        } else if (type.find("B777-200ER") != std::string::npos) {
            aircraft->setEmptyWeight(145150);
            aircraft->setFuelCoefficient(11.2);
            aircraft->setCruiseSpeed(890);
        } else if (type.find("B767-300ER") != std::string::npos) {
            aircraft->setEmptyWeight(90010);
            aircraft->setFuelCoefficient(8.5);
            aircraft->setCruiseSpeed(850);
        } else if (type.find("B737 MAX 9") != std::string::npos) {
            aircraft->setEmptyWeight(45900);
            aircraft->setFuelCoefficient(3.7);
            aircraft->setCruiseSpeed(839);
        } else if (type.find("B737 MAX 8") != std::string::npos) {
            aircraft->setEmptyWeight(45200);
            aircraft->setFuelCoefficient(3.6);
            aircraft->setCruiseSpeed(839);
        } else if (type.find("B737-800") != std::string::npos) {
            aircraft->setEmptyWeight(41413);
            aircraft->setFuelCoefficient(3.8);
            aircraft->setCruiseSpeed(828);
        } else {
            // 默认值(中型飞机)
            aircraft->setEmptyWeight(60000);
            aircraft->setFuelCoefficient(5.0);
            aircraft->setCruiseSpeed(850);
        }
    }
    
    AirlineData::initializeCrewMembers(crewMembers);
    AirlineData::initializeFlights(flights, aircrafts, crewMembers, airports);

    // 加载乘客数据
    DataLoader::loadPassengers("data/passengers.csv", passengers);
    
    // 将加载的乘客添加到树中 (只添加到树,不重复添加到向量)
    for (auto* passenger : passengers) {
        PassengerNode* newNode = new PassengerNode(passenger);
        if (passengerTree == nullptr) {
            passengerTree = newNode;
        } else {
            PassengerNode* current = passengerTree;
            while (true) {
                if (passenger->getPassportNumber() < current->passenger->getPassportNumber()) {
                    if (current->left == nullptr) {
                        current->left = newNode;
                        break;
                    }
                    current = current->left;
                } else {
                    if (current->right == nullptr) {
                        current->right = newNode;
                        break;
                    }
                    current = current->right;
                }
            }
        }
    }
    
    // 加载预订数据 (这会自动恢复座位状态)
    DataLoader::loadReservations("data/reservations.csv", reservations, passengers, flights);

    // 构建航班图 (用于转机搜索)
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
        std::cout << "1. Manage aircraft models" << std::endl;
        std::cout << "2. Manage flights" << std::endl;
        std::cout << "3. Manage crew" << std::endl;
        std::cout << "4. View passenger list" << std::endl;
        std::cout << "5. View flight status" << std::endl;
        std::cout << "6. Generate Flight Briefing" << std::endl;
        std::cout << "7. Generate Flight Plan for Crew" << std::endl;
        std::cout << "0. Back to Main Menu" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        switch (choice) {
            case 1: manageAircrafts(); break;
            case 2: manageFlights(); break;
            case 3: manageCrew(); break;
            case 4: viewPassengerList(); break;
            case 5: viewFlightStatus(); break;
            case 6: generateFlightBriefing(); break;
            case 7: generateFlightPlan(); break;
            case 0: break;
            default: std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);
}

// 乘客登录
bool AirlineReservationSystem::passengerLogin() {
    std::cout << "\n========== Passenger Login / Registration ==========" << std::endl;
    std::cout << "1. Login with existing passport number" << std::endl;
    std::cout << "2. Register as new passenger" << std::endl;
    std::cout << "Enter your choice: ";
    
    int choice;
    std::cin >> choice;
    
    if (choice == 1) {
        // 现有乘客登录
        std::string passportNumber;
        std::cout << "\nEnter your passport number: ";
        std::cin >> passportNumber;
        
        if (findPassenger(passportNumber) == nullptr) {
            std::cout << "Passenger not found. Please register first." << std::endl;
            return false;
        } else {
            std::cout << "Welcome back, " << findPassenger(passportNumber)->getName() << "!" << std::endl;
            return true;
        }
    } else if (choice == 2) {
        // 新乘客注册
        std::string name, passportNumber;
        
        std::cout << "\n=== New Passenger Registration ===" << std::endl;
        std::cout << "Enter your name: ";
        std::cin.ignore(); // 清除输入缓冲区
        std::getline(std::cin, name);
        
        std::cout << "Enter your passport number: ";
        std::cin >> passportNumber;
        
        // 检查护照号是否已存在
        if (findPassenger(passportNumber) != nullptr) {
            std::cout << "This passport number is already registered. Please login instead." << std::endl;
            return false;
        }
        
        // 创建新乘客
        addPassenger(new Passenger(name, passportNumber));
        std::cout << "\nRegistration successful!" << std::endl;
        std::cout << "Welcome, " << name << "!" << std::endl;
        std::cout << "Your passport number: " << passportNumber << std::endl;
        
        // 保存乘客数据到CSV
        savePassengersData();
        return true;
    } else {
        std::cout << "Invalid choice." << std::endl;
        return false;
    }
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
        
        // 保存更改到CSV
        saveReservationsData();
        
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
            
            // 保存更改到CSV
            saveReservationsData();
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

// 管理飞机型号
void AirlineReservationSystem::manageAircrafts() {
    int choice;
    std::cout << "\n--- Aircraft Model Management ---" << std::endl;
    std::cout << "1. Add new aircraft model" << std::endl;
    std::cout << "2. View all aircraft models" << std::endl;
    std::cout << "0. Back to Admin Menu" << std::endl;
    std::cout << "Enter your choice: ";
    std::cin >> choice;

    switch (choice) {
        case 1: addAircraftModel(); break;
        case 2: 
            std::cout << "\n--- All Aircraft Models ---" << std::endl;
            for (const auto& aircraft : aircrafts) {
                std::cout << "- " << aircraft->getType() << " (Total Seats: " << aircraft->getTotalSeats() << ")" << std::endl;
            }
            break;
        case 0: break;
        default: std::cout << "Invalid choice." << std::endl;
    }
}

// 添加飞机型号
void AirlineReservationSystem::addAircraftModel() {
    std::string type;
    int fc, bc, pe, ec, spr;
    std::cout << "Enter new aircraft type name: ";
    std::cin >> type;
    std::cout << "Enter number of First Class rows: ";
    std::cin >> fc;
    std::cout << "Enter number of Business Class rows: ";
    std::cin >> bc;
    std::cout << "Enter number of Premium Economy rows: ";
    std::cin >> pe;
    std::cout << "Enter number of Economy Class rows: ";
    std::cin >> ec;
    std::cout << "Enter number of seats per row: ";
    std::cin >> spr;

    aircrafts.push_back(new Aircraft(type, fc, bc, pe, ec, spr));
    std::cout << "Aircraft model " << type << " added successfully." << std::endl;
    
    // 保存到CSV文件
    saveAircraftsData();
}


// 管理航班
void AirlineReservationSystem::manageFlights() {
    int choice;
    std::cout << "\n--- Flight Management ---" << std::endl;
    std::cout << "1. Add new flight" << std::endl;
    std::cout << "2. Remove flight" << std::endl;
    std::cout << "3. View all flights" << std::endl;
    std::cout << "0. Back to Admin Menu" << std::endl;
    std::cout << "Enter your choice: ";
    std::cin >> choice;

    switch (choice) {
        case 1: addFlight(); break;
        case 2: removeFlight(); break;
        case 3: searchFlights(); break;
        case 0: break;
        default: std::cout << "Invalid choice." << std::endl;
    }
}

// 添加航班
void AirlineReservationSystem::addFlight() {
    std::string fn, origin, dest, dep, arr, acType;
    std::cout << "Enter new flight number: ";
    std::cin >> fn;
    std::cout << "Enter origin: ";
    std::cin >> origin;
    std::cout << "Enter destination: ";
    std::cin >> dest;
    std::cout << "Enter departure time (HH:MM): ";
    std::cin >> dep;
    std::cout << "Enter arrival time (HH:MM): ";
    std::cin >> arr;
    std::cout << "Enter aircraft type: ";
    std::cin >> acType;

    Aircraft* selectedAircraft = nullptr;
    for (auto& ac : aircrafts) {
        if (ac->getType() == acType) {
            selectedAircraft = ac;
            break;
        }
    }

    if (selectedAircraft) {
        Flight* newFlight = new Flight(fn, origin, dest, dep, arr, selectedAircraft);
        flights.push_back(newFlight);
        flightGraph[origin].push_back(newFlight); // 更新图
        std::cout << "Flight " << fn << " added successfully." << std::endl;
        
        // 保存到CSV文件
        saveFlightsData();
    } else {
        std::cout << "Error: Aircraft type '" << acType << "' not found." << std::endl;
    }
}

// 删除航班
void AirlineReservationSystem::removeFlight() {
    std::string flightNumber;
    std::cout << "Enter flight number to remove: ";
    std::cin >> flightNumber;

    // 从主列表删除
    auto it = std::remove_if(flights.begin(), flights.end(), [&](Flight* flight) {
        if (flight->getFlightNumber() == flightNumber) {
            // 从图中删除
            auto& graphNode = flightGraph[flight->getOrigin()];
            graphNode.erase(std::remove(graphNode.begin(), graphNode.end(), flight), graphNode.end());
            delete flight;
            return true;
        }
        return false;
    });

    if (it != flights.end()) {
        flights.erase(it, flights.end());
        std::cout << "Flight " << flightNumber << " removed successfully." << std::endl;
        
        // 保存到CSV文件
        saveFlightsData();
    } else {
        std::cout << "Flight " << flightNumber << " not found." << std::endl;
    }
}

// 管理机组成员
void AirlineReservationSystem::manageCrew() {
    int choice;
    do {
        std::cout << "\n--- Crew Management ---" << std::endl;
        std::cout << "1. Add new crew member" << std::endl;
        std::cout << "2. View all crew members" << std::endl;
        std::cout << "3. Assign crew to a flight" << std::endl;
        std::cout << "0. Back to Admin Menu" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        switch (choice) {
            case 1: addCrewMember(); break;
            case 2: viewCrewMembers(); break;
            case 3: assignCrewToFlight(); break;
            case 0: break;
            default: std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 0);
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
        flight->viewCrew();
    } else {
        std::cout << "Flight not found." << std::endl;
    }
}

// 生成航线飞行简报
void AirlineReservationSystem::generateFlightBriefing() {
    std::string flightNumber;
    std::cout << "Enter flight number for briefing: ";
    std::cin >> flightNumber;

    Flight* flight = findFlight(flightNumber);
    if (!flight) {
        std::cout << "Flight not found." << std::endl;
        return;
    }

    std::cout << "\n--- Flight Briefing for " << flightNumber << " ---" << std::endl;
    std::cout << "Route: " << flight->getOrigin() << " -> " << flight->getDestination() << std::endl;
    std::cout << "Aircraft: " << flight->getAircraft()->getType() << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    // 统计预订
    int fc_booked = 0, bc_booked = 0, ec_booked = 0;
    std::vector<Passenger*> confirmedPassengers;
    for (const auto& pair : reservations) {
        Reservation* res = pair.second;
        if (res->getFlight() == flight && res->getStatus() == ReservationStatus::CONFIRMED) {
            confirmedPassengers.push_back(res->getPassenger());
            switch (res->getSeat()->getType()) {
                case SeatType::FIRST_CLASS: fc_booked++; break;
                case SeatType::BUSINESS_CLASS: bc_booked++; break;
                case SeatType::ECONOMY_CLASS: ec_booked++; break;
            }
        }
    }

    // 统计座位
    int fc_total = flight->getAircraft()->getSeatCountByType(SeatType::FIRST_CLASS);
    int bc_total = flight->getAircraft()->getSeatCountByType(SeatType::BUSINESS_CLASS);
    int ec_total = flight->getAircraft()->getSeatCountByType(SeatType::ECONOMY_CLASS);
    int total_seats = flight->getAircraft()->getTotalSeats();
    int total_booked = fc_booked + bc_booked + ec_booked;

    // 显示预订统计
    std::cout << "Booking Statistics:" << std::endl;
    if (fc_total > 0) std::cout << "  First Class: " << fc_booked << "/" << fc_total << " (" << std::fixed << std::setprecision(1) << (fc_total > 0 ? (double)fc_booked/fc_total*100 : 0.0) << "%)" << std::endl;
    if (bc_total > 0) std::cout << "  Business Class: " << bc_booked << "/" << bc_total << " (" << (bc_total > 0 ? (double)bc_booked/bc_total*100 : 0.0) << "%)" << std::endl;
    if (ec_total > 0) std::cout << "  Economy Class: " << ec_booked << "/" << ec_total << " (" << (ec_total > 0 ? (double)ec_booked/ec_total*100 : 0.0) << "%)" << std::endl;
    std::cout << "  Total: " << total_booked << "/" << total_seats << " (" << (total_seats > 0 ? (double)total_booked/total_seats*100 : 0.0) << "%)" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    // 显示乘客名单
    std::cout << "Confirmed Passenger Manifest:" << std::endl;
    if (confirmedPassengers.empty()) {
        std::cout << "  No confirmed passengers." << std::endl;
    } else {
        for (const auto& p : confirmedPassengers) {
            std::cout << "  - " << p->getName() << " (Passport: " << p->getPassportNumber() << ")" << std::endl;
        }
    }
    std::cout << "----------------------------------------" << std::endl;

    // 显示机组
    flight->viewCrew();
    std::cout << "--- End of Briefing ---" << std::endl;
}

// 生成飞行计划
void AirlineReservationSystem::generateFlightPlan() {
    std::string flightNumber;
    std::cout << "Enter flight number for flight plan: ";
    std::cin >> flightNumber;

    Flight* flight = findFlight(flightNumber);
    if (!flight) {
        std::cout << "Flight not found." << std::endl;
        return;
    }

    FlightPlan plan(flight);

    // 查找备降机场 (从目的地出发的直飞航班)
    std::vector<std::string> alternates;
    if (flightGraph.count(flight->getDestination())) {
        for (const auto& f : flightGraph.at(flight->getDestination())) {
            alternates.push_back(f->getDestination());
        }
    }
    plan.setAlternateAirports(alternates);

    plan.display();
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

// 添加乘客 (插入到树中和向量中)
void AirlineReservationSystem::addPassenger(Passenger* passenger) {
    // 检查是否已存在
    if (findPassenger(passenger->getPassportNumber()) != nullptr) {
        return; // 已存在,不重复添加
    }
    
    // 添加到树中
    PassengerNode* newNode = new PassengerNode(passenger);
    if (passengerTree == nullptr) {
        passengerTree = newNode;
    } else {
        PassengerNode* current = passengerTree;
        while (true) {
            if (passenger->getPassportNumber() < current->passenger->getPassportNumber()) {
                if (current->left == nullptr) {
                    current->left = newNode;
                    break;
                }
                current = current->left;
            } else {
                if (current->right == nullptr) {
                    current->right = newNode;
                    break;
                }
                current = current->right;
            }
        }
    }
    
    // 添加到向量中
    passengers.push_back(passenger);
}

// 显示乘客 (中序遍历)
void AirlineReservationSystem::displayPassengers(PassengerNode* node) {
    if (node == nullptr) return;
    displayPassengers(node->left);
    std::cout << "Name: " << node->passenger->getName() << ", Passport: " << node->passenger->getPassportNumber() << std::endl;
    displayPassengers(node->right);
}

// 添加机组成员
void AirlineReservationSystem::addCrewMember() {
    std::string id, name;
    int roleChoice;
    std::cout << "Enter crew ID: ";
    std::cin >> id;
    std::cout << "Enter crew name: ";
    std::cin >> name;
    std::cout << "Select role (1: Pilot, 2: Cabin Crew): ";
    std::cin >> roleChoice;
    CrewRole role = (roleChoice == 1) ? CrewRole::PILOT : CrewRole::CABIN_CREW;

    Crew* newCrew = new Crew(id, name, role);

    if (role == CrewRole::PILOT) {
        int numQualifications;
        std::cout << "Enter number of aircraft qualifications: ";
        std::cin >> numQualifications;
        for (int i = 0; i < numQualifications; ++i) {
            std::string acType;
            std::cout << "Enter qualified aircraft type " << i + 1 << ": ";
            std::cin >> acType;
            newCrew->addQualification(acType);
        }
    }

    crewMembers.push_back(newCrew);
    std::cout << "Crew member " << name << " added successfully." << std::endl;
    
    // 保存到CSV文件
    saveCrewData();
}

// 查看所有机组成员
void AirlineReservationSystem::viewCrewMembers() {
    std::cout << "\n--- All Crew Members ---" << std::endl;
    for (const auto& member : crewMembers) {
        std::cout << "ID: " << member->getId() << ", Name: " << member->getName()
                  << ", Role: " << (member->getRole() == CrewRole::PILOT ? "Pilot" : "Cabin Crew") << std::endl;
        if (member->getRole() == CrewRole::PILOT) {
            const auto& qualifications = member->getQualifications();
            if (!qualifications.empty()) {
                std::cout << "  Qualifications: ";
                for (const auto& type : qualifications) {
                    std::cout << type << " ";
                }
                std::cout << std::endl;
            }
        }
    }
}

// 分配机组到航班
void AirlineReservationSystem::assignCrewToFlight() {
    std::string flightNumber;
    std::cout << "Enter flight number to assign crew: ";
    std::cin >> flightNumber;

    Flight* flight = findFlight(flightNumber);
    if (!flight) {
        std::cout << "Flight not found." << std::endl;
        return;
    }

    std::cout << "Assigning crew for flight " << flight->getFlightNumber()
              << " on aircraft " << flight->getAircraft()->getType() << std::endl;

    std::vector<Crew*> assigned;
    std::string crewId;
    std::cout << "Enter crew IDs to assign (enter 'done' to finish):" << std::endl;

    while (std::cin >> crewId && crewId != "done") {
        Crew* member = nullptr;
        for (auto& m : crewMembers) {
            if (m->getId() == crewId) {
                member = m;
                break;
            }
        }

        if (member) {
            // 检查机长资质
            if (member->getRole() == CrewRole::PILOT) {
                bool qualified = false;
                for (const auto& type : member->getQualifications()) {
                    if (type == flight->getAircraft()->getType()) {
                        qualified = true;
                        break;
                    }
                }
                if (qualified) {
                    assigned.push_back(member);
                    std::cout << "Pilot " << member->getName() << " assigned." << std::endl;
                } else {
                    std::cout << "Error: Pilot " << member->getName() << " is not qualified for " << flight->getAircraft()->getType() << "." << std::endl;
                }
            } else {
                assigned.push_back(member);
                std::cout << "Cabin crew " << member->getName() << " assigned." << std::endl;
            }
        } else {
            std::cout << "Crew member with ID " << crewId << " not found." << std::endl;
        }
    }

    flight->assignCrew(assigned);
    std::cout << "Crew assignment for flight " << flightNumber << " completed." << std::endl;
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

// 保存所有数据到CSV文件
void AirlineReservationSystem::saveAllData() {
    saveAircraftsData();
    saveFlightsData();
    saveCrewData();
    savePassengersData();
    saveReservationsData();
}

// 保存飞机数据
void AirlineReservationSystem::saveAircraftsData() {
    DataLoader::saveAircrafts("data/aircrafts.csv", aircrafts);
}

// 保存航班数据
void AirlineReservationSystem::saveFlightsData() {
    DataLoader::saveFlights("data/flights.csv", flights);
}

// 保存机组成员数据
void AirlineReservationSystem::saveCrewData() {
    DataLoader::saveCrewMembers("data/crew.csv", crewMembers);
}

// 保存乘客数据
void AirlineReservationSystem::savePassengersData() {
    DataLoader::savePassengers("data/passengers.csv", passengers);
}

// 保存预订数据
void AirlineReservationSystem::saveReservationsData() {
    DataLoader::saveReservations("data/reservations.csv", reservations);
}
