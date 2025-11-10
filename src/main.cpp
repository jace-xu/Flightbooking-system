#include "AirlineReservationSystem.h"
#include "PassengerUI.h"
#include <iostream>
#include <windows.h>

int main() {
    // 创建系统实例
    AirlineReservationSystem ars;
    
    // 显示模式选择
    std::cout << "\n========================================" << std::endl;
    std::cout << "  Airline Reservation System" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nPlease select system mode:" << std::endl;
    std::cout << "1. Passenger System (GUI)" << std::endl;
    std::cout << "2. Administrator System (Console)" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "\nEnter your choice: ";
    
    int choice;
    std::cin >> choice;
    std::cin.ignore(); // 清除输入缓冲
    
    switch (choice) {
        case 1: {
            // 启动乘客GUI系统
            std::cout << "Starting Passenger GUI System..." << std::endl;
            
            // 隐藏控制台窗口
            ShowWindow(GetConsoleWindow(), SW_HIDE);
            
            PassengerUI ui(&ars);
            ui.show();
            break;
        }
        case 2: {
            // 启动管理员控制台系统
            std::cout << "Starting Administrator Console System..." << std::endl;
            ars.runAdminConsole();
            break;
        }
        case 0:
            std::cout << "Thank you for using the system. Goodbye!" << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Exiting..." << std::endl;
            break;
    }
    
    return 0;
}
