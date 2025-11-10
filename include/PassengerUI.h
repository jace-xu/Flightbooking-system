#ifndef PASSENGER_UI_H
#define PASSENGER_UI_H

#include <windows.h>
#include <string>
#include "AirlineReservationSystem.h"

// 乘客UI类 - 使用Win32 API创建图形界面
class PassengerUI {
public:
    PassengerUI(AirlineReservationSystem* system);
    ~PassengerUI();

    // 显示主窗口
    void show();
    
    // 窗口过程
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

private:
    AirlineReservationSystem* system;
    HWND hwndMain;
    HWND hwndLoginButton;
    HWND hwndRegisterButton;
    HWND hwndPassportEdit;
    HWND hwndNameEdit;
    
    // 控件ID定义
    static const int ID_BTN_LOGIN = 101;
    static const int ID_BTN_REGISTER = 102;
    static const int ID_BTN_SEARCH = 103;
    static const int ID_BTN_BOOK = 104;
    static const int ID_BTN_PAY = 105;
    static const int ID_BTN_CHECKIN = 106;
    static const int ID_BTN_VIEW_ORDERS = 107;
    static const int ID_BTN_CANCEL = 108;
    static const int ID_BTN_PROFILE = 109;
    static const int ID_EDIT_PASSPORT = 201;
    static const int ID_EDIT_NAME = 202;
    static const int ID_EDIT_ORIGIN = 203;
    static const int ID_EDIT_DEST = 204;
    static const int ID_EDIT_DATE = 205;
    static const int ID_LIST_FLIGHTS = 301;
    static const int ID_LIST_ORDERS = 302;
    
    // 创建窗口
    bool createMainWindow();
    
    // 显示不同的界面
    void showLoginScreen();
    void showMainMenu();
    void showSearchScreen();
    void showBookingScreen();
    void showOrdersScreen();
    
    // 处理按钮点击
    void handleLogin();
    void handleRegister();
    void handleSearch();
    void handleBook();
    void handlePay();
    void handleCheckIn();
    void handleViewOrders();
    void handleCancel();
    void handleProfile();
    
    // 辅助函数
    void clearWindow();
    std::string getEditText(HWND hwndEdit);
    void setEditText(HWND hwndEdit, const std::string& text);
    void showMessage(const std::string& message, const std::string& title = "Info");
};

#endif // PASSENGER_UI_H
