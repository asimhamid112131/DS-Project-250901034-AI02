@echo off
cd /d "%~dp0.."
SmartGymEquipmentAllocation.exe --generate
if errorlevel 1 echo Dataset generation failed.
pause
