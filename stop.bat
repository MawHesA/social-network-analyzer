
@echo off
setlocal

set "ROOT=%~dp0"
set "RUNTIME=%ROOT%runtime"
set "SNA_ROOT=%ROOT%"

echo.
echo ========================================
echo      STOP SOCIAL NETWORK ANALYZER
echo ========================================
echo.

powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "$root=$env:SNA_ROOT.TrimEnd([char]92); $backend=Join-Path $root 'backend\build\sna_server.exe'; $frontend=Join-Path $root 'frontend'; $targets=Get-CimInstance Win32_Process | Where-Object { ($_.Name -eq 'sna_server.exe' -and $_.ExecutablePath -eq $backend) -or ($_.Name -eq 'node.exe' -and $_.CommandLine -like ('*' + $frontend + '*')) }; if ($targets) { foreach ($p in $targets) { Write-Host ('Stopping ' + $p.Name + ' PID ' + $p.ProcessId); Stop-Process -Id $p.ProcessId -Force -ErrorAction SilentlyContinue } } else { Write-Host 'No project servers found.' }"

if exist "%RUNTIME%\backend.pid" del /q "%RUNTIME%\backend.pid"
if exist "%RUNTIME%\frontend.pid" del /q "%RUNTIME%\frontend.pid"

echo.
echo Stop request completed.
pause
