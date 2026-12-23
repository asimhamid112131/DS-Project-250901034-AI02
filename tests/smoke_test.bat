@echo off
setlocal
cd /d "%~dp0.."

if not exist SmartGymEquipmentAllocation.exe (
    echo Build the project first using build.bat.
    exit /b 1
)

set "TESTDIR=%TEMP%\gym_smoke_%RANDOM%_%RANDOM%"
mkdir "%TESTDIR%" || exit /b 1

for %%S in (1 2 3) do (
    call :test %%S
    if errorlevel 1 goto failed
)

echo All three data structures passed the smoke tests.
rmdir /s /q "%TESTDIR%"
exit /b 0

:test
(
    echo %1
    echo 1
    echo 101
    echo 2
    echo 101
    echo 501
    echo 1
    echo 101
    echo 2
    echo 101
    echo 3
    echo 101
    echo 3
    echo 101
    echo 1
    echo 101
    echo 1
    echo 100001
    echo 0
) > "%TESTDIR%\input.txt"

SmartGymEquipmentAllocation.exe < "%TESTDIR%\input.txt" > "%TESTDIR%\structure_%1.txt"
if errorlevel 1 exit /b 1

findstr /C:"Total Records: 100000" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Equipment Allocated Successfully!" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Status: Allocated" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Member ID: 501" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Equipment already allocated!" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Equipment Released Successfully!" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Equipment is already available!" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Status: Available" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1
findstr /C:"Equipment Not Found!" "%TESTDIR%\structure_%1.txt" >nul || exit /b 1

echo Structure %1: PASS
exit /b 0

:failed
echo A smoke test failed. Open the logs in:
echo %TESTDIR%
exit /b 1
