@echo off
setlocal
cd /d "%~dp0"

set "CXX=g++"
where g++ >nul 2>&1
if errorlevel 1 set "CXX=C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe"

"%CXX%" -std=c++11 src\SmartGymEquipmentAllocation.cpp -o SmartGymEquipmentAllocation.exe -lpsapi
if errorlevel 1 (
    echo Build failed. Check the compiler path and error messages.
    exit /b 1
)

echo Build completed successfully.
exit /b 0
