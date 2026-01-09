@echo off
echo Compiling Test Harness...
g++ -std=c++17 tests/TestHarness.cpp -o TestHarness.exe -static-libgcc -static-libstdc++
if %errorlevel% neq 0 (
    echo Compile Failed!
    pause
    exit /b
)
echo Success! Run TestHarness.exe to simulate a game.
pause
