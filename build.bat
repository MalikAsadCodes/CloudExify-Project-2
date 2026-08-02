@echo off
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o student_system.exe
if %errorlevel% neq 0 (
    echo Build failed.
    pause
    exit /b %errorlevel%
)
echo Build successful.
if /I "%~1"=="--build-only" exit /b 0
student_system.exe
pause
