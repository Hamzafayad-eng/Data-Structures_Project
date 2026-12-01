@echo off
REM Streetlight Repair Desk - one-click build & run (Windows)
REM Build a fresh executable from Source_Code\main.cpp and its local headers.
cd /d "%~dp0"

set "OUTPUT=streetlight_app.exe"
echo Building Streetlight Repair Desk...
g++ -std=c++11 -O2 -Wall -Wextra -Wpedantic Source_Code\main.cpp -o "%OUTPUT%"

if %errorlevel% neq 0 (
    echo.
    echo Build FAILED.
    echo Make sure MinGW g++ is installed and its bin folder is in PATH.
    echo Test it in CMD:  g++ --version
    pause
    exit /b 1
)

echo Build OK: %OUTPUT%
echo.
"%OUTPUT%"
pause
