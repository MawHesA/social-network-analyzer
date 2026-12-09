
@echo off
setlocal EnableExtensions

set "ROOT=%~dp0"
set "BACKEND=%ROOT%backend"
set "FRONTEND=%ROOT%frontend"
set "RUNTIME=%ROOT%runtime"
set "DATASET=%BACKEND%\data\facebook_combined.txt"
set "SERVER=%BACKEND%\build\sna_server.exe"

echo.
echo ========================================
echo      SOCIAL NETWORK ANALYZER
echo ========================================
echo.

if not exist "%DATASET%" goto :not_ready
if not exist "%SERVER%" goto :not_ready
if not exist "%FRONTEND%\node_modules" goto :not_ready

if not exist "%RUNTIME%" mkdir "%RUNTIME%"

call :check_pid "%RUNTIME%\backend.pid" "backend"
if errorlevel 1 goto :already_running

call :check_pid "%RUNTIME%\frontend.pid" "frontend"
if errorlevel 1 goto :already_running

netstat -ano | findstr /R /C:":8080 .*LISTENING" >nul
if not errorlevel 1 goto :port_busy

netstat -ano | findstr /R /C:":5173 .*LISTENING" >nul
if not errorlevel 1 goto :port_busy

set "SNA_ROOT=%ROOT%"

echo Starting backend...

powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; $command='title SNA_PROJECT_BACKEND && call ""' + $env:SNA_ROOT + 'backend\build\sna_server.exe""'; $p=Start-Process -FilePath 'cmd.exe' -WorkingDirectory ($env:SNA_ROOT + 'backend') -ArgumentList @('/k',$command) -PassThru; Set-Content -Path ($env:SNA_ROOT + 'runtime\backend.pid') -Value $p.Id -Encoding ascii"

if errorlevel 1 goto :error

echo Starting frontend...

powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; $command='title SNA_PROJECT_FRONTEND && call npm.cmd run dev'; $p=Start-Process -FilePath 'cmd.exe' -WorkingDirectory ($env:SNA_ROOT + 'frontend') -ArgumentList @('/k',$command) -PassThru; Set-Content -Path ($env:SNA_ROOT + 'runtime\frontend.pid') -Value $p.Id -Encoding ascii"

if errorlevel 1 goto :error

echo.
echo Waiting for servers to initialize...
timeout /t 3 /nobreak >nul

start "" "http://localhost:5173"

echo.
echo ========================================
echo  Backend and frontend launch requested.
echo  Frontend: http://localhost:5173
echo  Backend:  http://localhost:8080
echo ========================================
echo.
echo Use stop.bat to stop project processes.
echo.

exit /b 0


:check_pid
if not exist "%~1" exit /b 0

set "PROJECT_PID="
set /p PROJECT_PID=<"%~1"

if not defined PROJECT_PID (
    del /q "%~1" 2>nul
    exit /b 0
)

tasklist /v /FI "PID eq %PROJECT_PID%" | findstr /I /C:"SNA_PROJECT_%~2" >nul

if not errorlevel 1 exit /b 1

del /q "%~1" 2>nul
exit /b 0


:not_ready
echo ERROR: Setup is incomplete.
echo Run setup.bat first.
exit /b 1


:already_running
echo ERROR: A project window is already running.
echo Use stop.bat before starting again.
exit /b 1


:port_busy
echo ERROR: Port 8080 or 5173 is already in use.
echo Close the conflicting application first.
exit /b 1


:error
echo.
echo ERROR: Could not start the application.
echo Check the backend and frontend terminal windows.
echo.
exit /b 1
