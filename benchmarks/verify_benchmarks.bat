@echo off
setlocal
cd /d "%~dp0"

if not exist benchmark_results.csv (
    echo benchmark_results.csv was not found in benchmarks.
    exit /b 1
)

powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; $rows=@(Import-Csv 'benchmark_results.csv'); if($rows.Count -ne 36){throw 'Expected 36 rows'}; foreach($n in 10000,25000,50000,100000){$g=@($rows | Where-Object {[int]$_.Records -eq $n}); if($g.Count -ne 9){throw ('Wrong row count for '+$n)}; if(@($g.Checksum | Sort-Object -Unique).Count -ne 1){throw ('Mismatched checksums at '+$n)}; foreach($s in 'Linked List','Sorted Array','AVL Tree'){foreach($t in 1,2,3){$r=@($g | Where-Object {$_.Structure -eq $s -and [int]$_.Trial -eq $t}); if($r.Count -ne 1){throw 'Missing or repeated structure/trial'}; if([int]$r[0].Operations -ne 12000 -or [double]$r[0].Build_ms -lt 0 -or [double]$r[0].Execution_ms -lt 0 -or [long]$r[0].Memory_bytes -le 0 -or [double]$r[0].Peak_RAM_MiB -le 0){throw 'Invalid measurement'}}}; Write-Host ($n.ToString()+' records: PASS')}; Write-Host 'All 36 benchmark trials passed validation.'"
if errorlevel 1 exit /b 1
exit /b 0
