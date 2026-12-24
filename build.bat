@echo off
chcp 65001 >nul
cd /d "%~dp0"
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -static grid.cpp saveImage.cpp dda.cpp polygon.cpp floodFill.cpp scanlineFill.cpp input.cpp demo.cpp compare.cpp main.cpp -o lab1.exe
if not errorlevel 1 echo OK
echo Press any key to continue . . .
pause >nul
