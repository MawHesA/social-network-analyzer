
@echo off
setlocal EnableExtensions

set "ROOT=%~dp0"
set "DATA_DIR=%ROOT%backend\data"
set "DATASET=%DATA_DIR%\facebook_combined.txt"
set "ARCHIVE=%DATA_DIR%\facebook_combined.txt.gz"

echo ========================================
echo      SOCIAL NETWORK ANALYZER SETUP
echo ========================================
echo.

where git >nul 2>&1 || goto :missing_git
where node >nul 2>&1 || goto :missing_node
where npm >nul 2>&1 || goto :missing_node
where cmake >nul 2>&1 || goto :missing_cmake
where g++ >nul 2>&1 || goto :missing_compiler
where mingw32-make >nul 2>&1 || goto :missing_make

if not exist "%DATA_DIR%" mkdir "%DATA_DIR%"

set "SNA_ARCHIVE=%ARCHIVE%"
set "SNA_DATASET=%DATASET%"

set "DATASET_VALID="
if exist "%DATASET%" (
    for %%F in ("%DATASET%") do if %%~zF GTR 100000 set "DATASET_VALID=1"
)

if defined DATASET_VALID (
    echo Dataset file found.
) else (
    echo Downloading Stanford SNAP dataset...

    if exist "%DATASET%" del /q "%DATASET%"
    if exist "%ARCHIVE%" del /q "%ARCHIVE%"

    powershell -NoProfile -ExecutionPolicy Bypass -Command "$ProgressPreference='SilentlyContinue'; Invoke-WebRequest -Uri 'https://snap.stanford.edu/data/facebook_combined.txt.gz' -OutFile $env:SNA_ARCHIVE"

    if errorlevel 1 goto :error

    echo Extracting dataset...

    powershell -NoProfile -ExecutionPolicy Bypass -Command "$ErrorActionPreference='Stop'; $inputStream=[System.IO.File]::OpenRead($env:SNA_ARCHIVE); try { $gzip=[System.IO.Compression.GzipStream]::new($inputStream,[System.IO.Compression.CompressionMode]::Decompress); try { $outputStream=[System.IO.File]::Create($env:SNA_DATASET); try { $gzip.CopyTo($outputStream) } finally { $outputStream.Dispose() } } finally { $gzip.Dispose() } } finally { $inputStream.Dispose() }"

    if errorlevel 1 goto :error

    del /q "%ARCHIVE%"
)

for %%F in ("%DATASET%") do if %%~zF LEQ 100000 goto :invalid_dataset

echo.
echo Installing frontend dependencies...

pushd "%ROOT%frontend"
call npm.cmd install
if errorlevel 1 (popd & goto :error)
popd

echo.
echo Configuring C++ backend...

pushd "%ROOT%backend"
cmake -S . -B build -G "MinGW Makefiles"
if errorlevel 1 (popd & goto :error)

echo.
echo Building backend...

cmake --build build
if errorlevel 1 (popd & goto :error)
popd

if not exist "%ROOT%backend\build\sna_server.exe" goto :build_failed

echo.
echo ========================================
echo SETUP COMPLETED SUCCESSFULLY!
echo Run run.bat to start the application.
echo ========================================
exit /b 0


:missing_git
echo ERROR: Git is missing.
echo https://git-scm.com/download/win
goto :error

:missing_node
echo ERROR: Node.js and npm are missing.
echo https://nodejs.org/
goto :error

:missing_cmake
echo ERROR: CMake is missing.
echo https://cmake.org/download/
goto :error

:missing_compiler
echo ERROR: g++ is missing.
echo Install MinGW-w64 through MSYS2.
echo https://www.msys2.org/
goto :error

:missing_make
echo ERROR: mingw32-make is missing.
echo Check your MinGW-w64 installation and PATH.
goto :error

:invalid_dataset
echo ERROR: Dataset extraction failed or file is incomplete.
goto :error

:build_failed
echo ERROR: Backend executable was not generated.
goto :error

:error
echo.
echo SETUP FAILED.
echo Fix the error above and run setup.bat again.
exit /b 1
