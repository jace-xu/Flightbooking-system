#include "PassengerUI.h"
#include "Order.h"
#include <commctrl.h>
#include <sstream>
#include <string>

#pragma comment(lib, "comctl32.lib")

// 全局实例指针，用于在窗口过程中访�?
static PassengerUI* g_pUI = nullptr;

PassengerUI::PassengerUI(AirlineReservationSystem* system) 
    : system(system), hwndMain(nullptr) {
    g_pUI = this;
}

PassengerUI::~PassengerUI() {
    if (hwndMain) {
        DestroyWindow(hwndMain);
    }
}

void PassengerUI::show() {
    // 初始�?Common Controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);
    
    if (createMainWindow()) {
        ShowWindow(hwndMain, SW_SHOW);
        UpdateWindow(hwndMain);
        
        // 消息循环
        MSG msg = {};
        while (GetMessage(&msg, NULL, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
}

bool PassengerUI::createMainWindow() {
    const char CLASS_NAME[] = "AirlineReservationPassengerWindow";
    
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    
    RegisterClass(&wc);
    
    hwndMain = CreateWindowEx(
        0,
        CLASS_NAME,
        "Airline Reservation System - Passenger",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL,
        NULL,
        GetModuleHandle(NULL),
        this
    );
    
    if (hwndMain == NULL) {
        return false;
    }
    
    // 显示登录界面
    showLoginScreen();
    
    return true;
}

void PassengerUI::showLoginScreen() {
    clearWindow();
    
    // 标题
    CreateWindow("STATIC", "Airline Reservation System",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 50, 400, 40,
        hwndMain, NULL, NULL, NULL);
    
    // 护照号标�?
    CreateWindow("STATIC", "Passport Number:",
        WS_VISIBLE | WS_CHILD,
        200, 150, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    // 护照号输入框
    hwndPassportEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 150, 250, 25,
        hwndMain, (HMENU)ID_EDIT_PASSPORT, NULL, NULL);
    
    // 姓名标签
    CreateWindow("STATIC", "Name (for registration):",
        WS_VISIBLE | WS_CHILD,
        200, 200, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    // 姓名输入�?
    hwndNameEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 200, 250, 25,
        hwndMain, (HMENU)ID_EDIT_NAME, NULL, NULL);
    
    // 登录按钮
    hwndLoginButton = CreateWindow("BUTTON", "Login",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        250, 280, 120, 40,
        hwndMain, (HMENU)ID_BTN_LOGIN, NULL, NULL);
    
    // 注册按钮
    hwndRegisterButton = CreateWindow("BUTTON", "Register",
        WS_VISIBLE | WS_CHILD,
        400, 280, 120, 40,
        hwndMain, (HMENU)ID_BTN_REGISTER, NULL, NULL);
}

void PassengerUI::showMainMenu() {
    clearWindow();
    
    // 标题
    CreateWindow("STATIC", "Welcome to Airline Reservation System",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        150, 30, 500, 30,
        hwndMain, NULL, NULL, NULL);
    
    int yPos = 100;
    int btnWidth = 250;
    int btnHeight = 45;
    int spacing = 15;
    int xPos = (800 - btnWidth) / 2;
    
    // 搜索航班按钮
    CreateWindow("BUTTON", "Search Flights",
        WS_VISIBLE | WS_CHILD,
        xPos, yPos, btnWidth, btnHeight,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
    yPos += btnHeight + spacing;
    
    // 支付按钮
    CreateWindow("BUTTON", "Pay for Ticket",
        WS_VISIBLE | WS_CHILD,
        xPos, yPos, btnWidth, btnHeight,
        hwndMain, (HMENU)ID_BTN_PAY, NULL, NULL);
    yPos += btnHeight + spacing;
    
    // 值机按钮
    CreateWindow("BUTTON", "Check In",
        WS_VISIBLE | WS_CHILD,
        xPos, yPos, btnWidth, btnHeight,
        hwndMain, (HMENU)ID_BTN_CHECKIN, NULL, NULL);
    yPos += btnHeight + spacing;
    
    // 查看订单按钮
    CreateWindow("BUTTON", "View My Orders",
        WS_VISIBLE | WS_CHILD,
        xPos, yPos, btnWidth, btnHeight,
        hwndMain, (HMENU)ID_BTN_VIEW_ORDERS, NULL, NULL);
    yPos += btnHeight + spacing;
    
    // 查看个人信息按钮
    CreateWindow("BUTTON", "My Profile",
        WS_VISIBLE | WS_CHILD,
        xPos, yPos, btnWidth, btnHeight,
        hwndMain, (HMENU)ID_BTN_PROFILE, NULL, NULL);
}

void PassengerUI::showSearchScreen() {
    clearWindow();
    
    // 标题
    CreateWindow("STATIC", "Search Flights",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 30, 400, 30,
        hwndMain, NULL, NULL, NULL);
    
    // 出发�?
    CreateWindow("STATIC", "Origin (e.g., PEK):",
        WS_VISIBLE | WS_CHILD,
        100, 100, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndOrigin = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        250, 100, 150, 25,
        hwndMain, (HMENU)ID_EDIT_ORIGIN, NULL, NULL);
    
    // 目的�?
    CreateWindow("STATIC", "Destination (e.g., LAX):",
        WS_VISIBLE | WS_CHILD,
        100, 140, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndDest = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        250, 140, 150, 25,
        hwndMain, (HMENU)ID_EDIT_DEST, NULL, NULL);
    
    // 日期
    CreateWindow("STATIC", "Date (YYYY-MM-DD):",
        WS_VISIBLE | WS_CHILD,
        100, 180, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndDate = CreateWindow("EDIT", "2025-11-15",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        250, 180, 150, 25,
        hwndMain, (HMENU)ID_EDIT_DATE, NULL, NULL);
    
    // 搜索按钮
    CreateWindow("BUTTON", "Search",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        450, 140, 100, 40,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
    
    // 航班列表
    HWND hwndList = CreateWindow(WC_LISTVIEW, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        50, 240, 700, 250,
        hwndMain, (HMENU)ID_LIST_FLIGHTS, NULL, NULL);
    
    // 设置列表视图的列
    LVCOLUMN lvc;
    lvc.mask = LVCF_TEXT | LVCF_WIDTH;
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Flight No";
    ListView_InsertColumn(hwndList, 0, &lvc);
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Origin";
    ListView_InsertColumn(hwndList, 1, &lvc);
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Destination";
    ListView_InsertColumn(hwndList, 2, &lvc);
    
    lvc.cx = 80;
    lvc.pszText = (LPSTR)"Departure";
    ListView_InsertColumn(hwndList, 3, &lvc);
    
    lvc.cx = 80;
    lvc.pszText = (LPSTR)"Arriva";
    ListView_InsertColumn(hwndList, 4, &lvc);
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Date";
    ListView_InsertColumn(hwndList, 5, &lvc);
    
    // 预订按钮
    CreateWindow("BUTTON", "Book Selected Flight",
        WS_VISIBLE | WS_CHILD,
        300, 510, 200, 40,
        hwndMain, (HMENU)ID_BTN_BOOK, NULL, NULL);
}

void PassengerUI::clearWindow() {
    // 销毁所有子窗口
    HWND hwndChild = GetWindow(hwndMain, GW_CHILD);
    while (hwndChild) {
        HWND hwndNext = GetWindow(hwndChild, GW_HWNDNEXT);
        DestroyWindow(hwndChild);
        hwndChild = hwndNext;
    }
}

std::string PassengerUI::getEditText(HWND hwndEdit) {
    int len = GetWindowTextLength(hwndEdit);
    if (len > 0) {
        char* buffer = new char[len + 1];
        GetWindowText(hwndEdit, buffer, len + 1);
        std::string result(buffer);
        delete[] buffer;
        return result;
    }
    return "";
}

void PassengerUI::setEditText(HWND hwndEdit, const std::string& text) {
    SetWindowText(hwndEdit, text.c_str());
}

void PassengerUI::showMessage(const std::string& message, const std::string& title) {
    MessageBox(hwndMain, message.c_str(), title.c_str(), MB_OK | MB_ICONINFORMATION);
}

void PassengerUI::handleLogin() {
    std::string passport = getEditText(hwndPassportEdit);
    
    if (passport.empty()) {
        showMessage("Please enter your passport number!", "Error");
        return;
    }
    
    // 调用系统登录
    if (system->loginPassenger(passport)) {
        Passenger* passenger = system->getCurrentPassenger();
        std::string msg = "Welcome back, " + passenger->getName() + "!";
        showMessage(msg, "Login Success");
        showMainMenu();
    } else {
        showMessage("Passenger not found. Please register first.", "Login Failed");
    }
}

void PassengerUI::handleRegister() {
    std::string passport = getEditText(hwndPassportEdit);
    std::string name = getEditText(hwndNameEdit);
    
    if (passport.empty() || name.empty()) {
        showMessage("Please enter both passport number and name!", "Error");
        return;
    }
    
    // 调用系统注册
    if (system->registerPassenger(name, passport)) {
        std::string msg = "Registration successful! Welcome, " + name + "!";
        showMessage(msg, "Registration Success");
        showMainMenu();
    } else {
        showMessage("This passport number is already registered. Please login instead.", "Registration Failed");
    }
}

void PassengerUI::handleSearch() {
    // 获取搜索条件
    HWND hwndOrigin = GetDlgItem(hwndMain, ID_EDIT_ORIGIN);
    HWND hwndDest = GetDlgItem(hwndMain, ID_EDIT_DEST);
    HWND hwndDate = GetDlgItem(hwndMain, ID_EDIT_DATE);
    
    if (!hwndOrigin || !hwndDest || !hwndDate) {
        // 如果控件不存在，显示搜索界面
        showSearchScreen();
        return;
    }
    
    std::string origin = getEditText(hwndOrigin);
    std::string dest = getEditText(hwndDest);
    std::string date = getEditText(hwndDate);
    
    if (origin.empty() || dest.empty() || date.empty()) {
        showMessage("Please fill in all search fields!", "Error");
        return;
    }
    
    // 搜索航班
    std::vector<Flight*> flights = system->searchFlights(origin, dest, date);
    
    // 显示结果
    HWND hwndList = GetDlgItem(hwndMain, ID_LIST_FLIGHTS);
    if (hwndList) {
        ListView_DeleteAllItems(hwndList);
        
        if (flights.empty()) {
            showMessage("No flights found for the selected route and date.", "Search Result");
            return;
        }
        
        // 添加航班到列�?
        for (size_t i = 0; i < flights.size(); ++i) {
            Flight* flight = flights[i];
            
            LVITEM lvi = {};
            lvi.mask = LVIF_TEXT;
            lvi.iItem = i;
            
            // 航班号
            lvi.pszText = const_cast<LPSTR>(flight->getFlightNumber().c_str());
            ListView_InsertItem(hwndList, &lvi);
            
            // 出发地
            ListView_SetItemText(hwndList, i, 1, const_cast<LPSTR>(flight->getOrigin().c_str()));
            
            // 目的地
            ListView_SetItemText(hwndList, i, 2, const_cast<LPSTR>(flight->getDestination().c_str()));
            
            // 出发时间
            ListView_SetItemText(hwndList, i, 3, const_cast<LPSTR>(flight->getDepartureTime().c_str()));
            
            // 到达时间
            ListView_SetItemText(hwndList, i, 4, const_cast<LPSTR>(flight->getArrivalTime().c_str()));
            
            // 日期
            ListView_SetItemText(hwndList, i, 5, const_cast<LPSTR>(flight->getFlightDate().c_str()));
        }
        
        showMessage("Found " + std::to_string(flights.size()) + " flight(s).", "Search Result");
    }
}

void PassengerUI::handleBook() {
    // 检查是否有登录
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    // 获取选中的航�?
    HWND hwndList = GetDlgItem(hwndMain, ID_LIST_FLIGHTS);
    if (!hwndList) {
        showMessage("Please search for flights first!", "Error");
        showSearchScreen();
        return;
    }
    
    int selectedIndex = ListView_GetNextItem(hwndList, -1, LVNI_SELECTED);
    if (selectedIndex == -1) {
        showMessage("Please select a flight to book!", "Error");
        return;
    }
    
    // 获取选中航班的信息
    char buffer[256];
    ListView_GetItemText(hwndList, selectedIndex, 0, buffer, 256);
    std::string flightNumber = buffer;
    
    ListView_GetItemText(hwndList, selectedIndex, 5, buffer, 256);
    std::string flightDate = buffer;
    
    // 弹出对话框选择舱位
    const char* seatTypes[] = {"Economy Class", "Premium Economy", "Business Class", "First Class"};
    std::string msg = "Select seat type:\n\n";
    for (int i = 0; i < 4; i++) {
        msg += std::to_string(i + 1) + ". " + seatTypes[i] + "\n";
    }
    
    // 简化处理，默认经济舱
    SeatType seatType = SeatType::ECONOMY_CLASS;
    
    // 创建订单
    Order* order = system->createBooking(flightNumber, flightDate, seatType);
    
    if (order) {
        std::string orderMsg = "Booking successful!\nOrder Number: " + order->getOrderNumber() + 
                              "\nTicket Price: $" + std::to_string(order->getTicketPrice()) +
                              "\n\nPlease proceed to payment.";
        showMessage(orderMsg, "Booking Success");
        showMainMenu();
    } else {
        showMessage("Booking failed. Please try again.", "Error");
    }
}

void PassengerUI::handleCheckIn() {
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    clearWindow();
    
    CreateWindow("STATIC", "Check In",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 50, 400, 30,
        hwndMain, NULL, NULL, NULL);
    
    CreateWindow("STATIC", "Order Number:",
        WS_VISIBLE | WS_CHILD,
        200, 150, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndOrderEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 150, 250, 25,
        hwndMain, (HMENU)ID_EDIT_ORIGIN, NULL, NULL);
    
    CreateWindow("STATIC", "Seat Number (e.g., 12A):",
        WS_VISIBLE | WS_CHILD,
        200, 200, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndSeatEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 200, 250, 25,
        hwndMain, (HMENU)ID_EDIT_DEST, NULL, NULL);
    
    CreateWindow("BUTTON", "Check In Now",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        300, 280, 120, 40,
        hwndMain, (HMENU)(ID_BTN_CHECKIN + 1000), NULL, NULL);
    
    CreateWindow("BUTTON", "Back",
        WS_VISIBLE | WS_CHILD,
        450, 280, 120, 40,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
}

void PassengerUI::handleViewOrders() {
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    clearWindow();
    
    // 标题
    CreateWindow("STATIC", "My Orders",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 30, 400, 30,
        hwndMain, NULL, NULL, NULL);
    
    // 订单列表
    HWND hwndList = CreateWindow(WC_LISTVIEW, "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
        50, 80, 700, 350,
        hwndMain, (HMENU)ID_LIST_ORDERS, NULL, NULL);
    
    // 设置�?
    LVCOLUMN lvc;
    lvc.mask = LVCF_TEXT | LVCF_WIDTH;
    
    lvc.cx = 120;
    lvc.pszText = (LPSTR)"Order Number";
    ListView_InsertColumn(hwndList, 0, &lvc);
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Flight";
    ListView_InsertColumn(hwndList, 1, &lvc);
    
    lvc.cx = 80;
    lvc.pszText = (LPSTR)"Date";
    ListView_InsertColumn(hwndList, 2, &lvc);
    
    lvc.cx = 80;
    lvc.pszText = (LPSTR)"Seat";
    ListView_InsertColumn(hwndList, 3, &lvc);
    
    lvc.cx = 80;
    lvc.pszText = (LPSTR)"Price";
    ListView_InsertColumn(hwndList, 4, &lvc);
    
    lvc.cx = 100;
    lvc.pszText = (LPSTR)"Status";
    ListView_InsertColumn(hwndList, 5, &lvc);
    
    // 获取订单
    std::vector<Order*> orders = system->getPassengerOrders(
        system->getCurrentPassenger()->getPassportNumber()
    );
    
    // 显示订单
    for (size_t i = 0; i < orders.size(); ++i) {
        Order* order = orders[i];
        
        LVITEM lvi = {};
        lvi.mask = LVIF_TEXT;
        lvi.iItem = i;
        
        // 订单号
        lvi.pszText = const_cast<LPSTR>(order->getOrderNumber().c_str());
        ListView_InsertItem(hwndList, &lvi);
        
        // 航班号
        ListView_SetItemText(hwndList, i, 1, const_cast<LPSTR>(order->getFlightNumber().c_str()));
        
        // 日期
        ListView_SetItemText(hwndList, i, 2, const_cast<LPSTR>(order->getFlightDate().c_str()));
        
        // 座位号
        ListView_SetItemText(hwndList, i, 3, const_cast<LPSTR>(order->getSeatNumber().c_str()));
        
        // 价格
        std::string priceStr = std::to_string(order->getTicketPrice());
        ListView_SetItemText(hwndList, i, 4, const_cast<LPSTR>(priceStr.c_str()));
        
        // 状态
        std::string statusStr;
        switch (order->getStatus()) {
            case OrderStatus::PENDING_PAYMENT: statusStr = "Pending Payment"; break;
            case OrderStatus::PAID: statusStr = "Paid"; break;
            case OrderStatus::CHECKED_IN: statusStr = "Checked In"; break;
            case OrderStatus::CANCELLED: statusStr = "Cancelled"; break;
        }
        ListView_SetItemText(hwndList, i, 5, const_cast<LPSTR>(statusStr.c_str()));
    }
    
    // 按钮
    CreateWindow("BUTTON", "Back to Menu",
        WS_VISIBLE | WS_CHILD,
        350, 450, 120, 40,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
    
    if (orders.empty()) {
        showMessage("You have no orders yet.", "Info");
    }
}

void PassengerUI::handlePay() {
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    // 简化处理：弹出输入框让用户输入订单号和信用卡号
    clearWindow();
    
    CreateWindow("STATIC", "Pay for Ticket",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 50, 400, 30,
        hwndMain, NULL, NULL, NULL);
    
    CreateWindow("STATIC", "Order Number:",
        WS_VISIBLE | WS_CHILD,
        200, 150, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndOrderEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 150, 250, 25,
        hwndMain, (HMENU)ID_EDIT_ORIGIN, NULL, NULL);
    
    CreateWindow("STATIC", "Credit Card (last 4 digits):",
        WS_VISIBLE | WS_CHILD,
        200, 200, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndCardEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 200, 250, 25,
        hwndMain, (HMENU)ID_EDIT_DEST, NULL, NULL);
    
    CreateWindow("BUTTON", "Pay Now",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        300, 280, 120, 40,
        hwndMain, (HMENU)ID_BTN_PAY, NULL, NULL);
    
    CreateWindow("BUTTON", "Back",
        WS_VISIBLE | WS_CHILD,
        450, 280, 120, 40,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
}

void PassengerUI::handleProfile() {
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    Passenger* p = system->getCurrentPassenger();
    
    std::string info = "Passenger Profile\n\n";
    info += "Name: " + p->getName() + "\n";
    info += "Passport: " + p->getPassportNumber() + "\n";
    info += "Loyalty Status: ";
    
    switch (p->getLoyaltyStatus()) {
        case LoyaltyStatus::NONE: info += "None"; break;
        case LoyaltyStatus::SILVER: info += "Silver"; break;
        case LoyaltyStatus::GOLD: info += "Gold"; break;
        case LoyaltyStatus::PLATINUM: info += "Platinum"; break;
    }
    
    showMessage(info, "My Profile");
}

void PassengerUI::handleCancel() {
    if (!system->getCurrentPassenger()) {
        showMessage("Please login first!", "Error");
        showLoginScreen();
        return;
    }
    
    clearWindow();
    
    CreateWindow("STATIC", "Cancel Order",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 50, 400, 30,
        hwndMain, NULL, NULL, NULL);
    
    CreateWindow("STATIC", "Order Number:",
        WS_VISIBLE | WS_CHILD,
        200, 150, 150, 25,
        hwndMain, NULL, NULL, NULL);
    
    HWND hwndOrderEdit = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        350, 150, 250, 25,
        hwndMain, (HMENU)ID_EDIT_ORIGIN, NULL, NULL);
    
    CreateWindow("BUTTON", "Cancel Order",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        300, 230, 120, 40,
        hwndMain, (HMENU)(ID_BTN_CANCEL + 1000), NULL, NULL);
    
    CreateWindow("BUTTON", "Back",
        WS_VISIBLE | WS_CHILD,
        450, 230, 120, 40,
        hwndMain, (HMENU)ID_BTN_SEARCH, NULL, NULL);
}

LRESULT CALLBACK PassengerUI::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    PassengerUI* pUI = g_pUI;
    
    switch (uMsg) {
        case WM_CREATE:
            return 0;
            
        case WM_COMMAND:
            if (pUI) {
                switch (LOWORD(wParam)) {
                    case ID_BTN_LOGIN:
                        pUI->handleLogin();
                        break;
                    case ID_BTN_REGISTER:
                        pUI->handleRegister();
                        break;
                    case ID_BTN_SEARCH:
                        pUI->handleSearch();
                        break;
                    case ID_BTN_BOOK:
                        pUI->handleBook();
                        break;
                    case ID_BTN_PAY: {
                        // 处理支付
                        HWND hwndOrderEdit = GetDlgItem(hwnd, ID_EDIT_ORIGIN);
                        HWND hwndCardEdit = GetDlgItem(hwnd, ID_EDIT_DEST);
                        
                        if (hwndOrderEdit && hwndCardEdit) {
                            std::string orderNum = pUI->getEditText(hwndOrderEdit);
                            std::string cardNum = pUI->getEditText(hwndCardEdit);
                            
                            if (orderNum.empty() || cardNum.empty()) {
                                pUI->showMessage("Please fill in all fields!", "Error");
                            } else if (pUI->system->payOrder(orderNum, cardNum)) {
                                pUI->showMessage("Payment successful! You can now check in.", "Success");
                                pUI->showMainMenu();
                            } else {
                                pUI->showMessage("Payment failed. Please check order number and status.", "Error");
                            }
                        } else {
                            pUI->handlePay();
                        }
                        break;
                    }
                    case ID_BTN_CHECKIN:
                        pUI->handleCheckIn();
                        break;
                    case ID_BTN_CHECKIN + 1000: {
                        // 实际执行值机
                        HWND hwndOrderEdit = GetDlgItem(hwnd, ID_EDIT_ORIGIN);
                        HWND hwndSeatEdit = GetDlgItem(hwnd, ID_EDIT_DEST);
                        
                        if (hwndOrderEdit && hwndSeatEdit) {
                            std::string orderNum = pUI->getEditText(hwndOrderEdit);
                            std::string seatNum = pUI->getEditText(hwndSeatEdit);
                            
                            if (orderNum.empty() || seatNum.empty()) {
                                pUI->showMessage("Please fill in all fields!", "Error");
                            } else if (pUI->system->checkInOrder(orderNum, seatNum)) {
                                pUI->showMessage("Check-in successful! Have a nice flight!", "Success");
                                pUI->showMainMenu();
                            } else {
                                pUI->showMessage("Check-in failed. Please check order number, payment status, and seat availability.", "Error");
                            }
                        }
                        break;
                    }
                    case ID_BTN_VIEW_ORDERS:
                        pUI->handleViewOrders();
                        break;
                    case ID_BTN_CANCEL:
                        pUI->handleCancel();
                        break;
                    case ID_BTN_CANCEL + 1000: {
                        // 实际执行取消
                        HWND hwndOrderEdit = GetDlgItem(hwnd, ID_EDIT_ORIGIN);
                        
                        if (hwndOrderEdit) {
                            std::string orderNum = pUI->getEditText(hwndOrderEdit);
                            
                            if (orderNum.empty()) {
                                pUI->showMessage("Please enter order number!", "Error");
                            } else if (pUI->system->cancelOrder(orderNum)) {
                                pUI->showMessage("Order cancelled successfully!", "Success");
                                pUI->showMainMenu();
                            } else {
                                pUI->showMessage("Cancel failed. Please check order number.", "Error");
                            }
                        }
                        break;
                    }
                    case ID_BTN_PROFILE:
                        pUI->handleProfile();
                        break;
                }
            }
            return 0;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

