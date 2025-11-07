#include "AirlineReservationSystem.h"
#include "FlightPlan.h"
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

    // 创建机组成员
    Crew* pilot1 = new Crew("P001", "Tom Smith", CrewRole::PILOT);
    pilot1->addQualification("Boeing 737");
    pilot1->addQualification("Airbus A320");
    crewMembers.push_back(pilot1);

    Crew* pilot2 = new Crew("P002", "John Williams", CrewRole::PILOT);
    pilot2->addQualification("Boeing 777");
    crewMembers.push_back(pilot2);

    crewMembers.push_back(new Crew("C001", "Mary Johnson", CrewRole::CABIN_CREW));
    crewMembers.push_back(new Crew("C002", "Linda Davis", CrewRole::CABIN_CREW));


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
    int fc, bc, ec, spr;
    std::cout << "Enter new aircraft type name: ";
    std::cin >> type;
    std::cout << "Enter number of First Class rows: ";
    std::cin >> fc;
    std::cout << "Enter number of Business Class rows: ";
    std::cin >> bc;
    std::cout << "Enter number of Economy Class rows: ";
    std::cin >> ec;
    std::cout << "Enter number of seats per row: ";
    std::cin >> spr;

    aircrafts.push_back(new Aircraft(type, fc, bc, ec, spr));
    std::cout << "Aircraft model " << type << " added successfully." << std::endl;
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
