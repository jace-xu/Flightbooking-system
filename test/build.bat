@echo off
echo Compiling Airline Reservation System with GUI...
echo.

g++ -g ^
    src/Aircraft.cpp ^
    src/AirlineData.cpp ^
    src/AirlineReservationSystem.cpp ^
    src/Airport.cpp ^
    src/Crew.cpp ^
    src/DataLoader.cpp ^
    src/Flight.cpp ^
    src/FlightCalculator.cpp ^
    src/FlightPlan.cpp ^
    src/Order.cpp ^
    src/OrderManager.cpp ^
    src/Passenger.cpp ^
    src/PassengerUI.cpp ^
    src/Reservation.cpp ^
    src/Seat.cpp ^
    src/main.cpp ^
    -I include -o airline_reservation.exe ^
    -lcomctl32 -lgdi32 -luser32 ^
    -static-libgcc -static-libstdc++ -static

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Compilation successful!
    echo executable created: airline_reservation.exe
    echo.
    echo Run the program to test:
    echo   1. Double-click airline_reservation.exe
    echo   2. Or run from command line: airline_reservation.exe
    echo.
) else (
    echo.
    echo Compilation failed! Please check the errors above.
    echo.
)

pause
