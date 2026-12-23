@echo off
cd /d "%~dp0"

echo Records,Structure,Trial,Operations,Build_ms,Execution_ms,Memory_bytes,Peak_RAM_MiB,Checksum>benchmark_results.csv

for %%N in (10000 25000 50000 100000) do (
    for %%R in (1 2 3) do (
        for %%S in (1 2 3) do (
            echo Testing %%N records - Structure %%S - Trial %%R
            SmartGymEquipmentAllocation.exe --bench %%N %%S %%R >> benchmark_results.csv
            if errorlevel 1 goto failed
        )
    )
)

echo.
echo Benchmark Completed Successfully!
pause
exit /b 0

:failed
echo Benchmark Failed!
pause
exit /b 1