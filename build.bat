@echo off
rem  Windows build script for ERL-HUB (needs MinGW-w64 g++ 9 or newer in PATH).
setlocal EnableDelayedExpansion
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found. Install MinGW-w64 and add its "bin" folder to PATH.
    exit /b 1
)

set "SOURCES="
for %%f in (src\*.cpp) do set SOURCES=!SOURCES! "%%f"

echo Compiling...
rem  -static: the .exe then runs even if the MinGW DLLs are not in PATH.
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude %SOURCES% -o erlhub.exe -static
if errorlevel 1 (
    echo BUILD FAILED.
    exit /b 1
)

echo BUILD SUCCESSFUL.
echo   erlhub.exe          interactive menu
echo   erlhub.exe --demo   automatic demonstration
exit /b 0
