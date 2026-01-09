@echo off
echo Compiling SmileyFreeze...
g++ -std=c++17 -Isrc -Ithirdparty/imgui -Ithirdparty/imgui/backends -Ithirdparty src/main.cpp src/gui/Gui.cpp src/core/Process.cpp src/core/Freeze.cpp src/core/Hotkey.cpp src/core/Scanner.cpp src/core/Threads.cpp thirdparty/imgui/imgui.cpp thirdparty/imgui/imgui_draw.cpp thirdparty/imgui/imgui_tables.cpp thirdparty/imgui/imgui_widgets.cpp thirdparty/imgui/imgui_demo.cpp thirdparty/imgui/backends/imgui_impl_win32.cpp thirdparty/imgui/backends/imgui_impl_dx11.cpp -o SmileyFreeze.exe -ld3d11 -ld3dcompiler -ldxgi -ldwmapi -lwinmm -lgdi32 -static-libgcc -static-libstdc++
if %errorlevel% neq 0 (
    echo Compilation Failed!
    pause
    exit /b %errorlevel%
)
echo Compilation Success! Run SmileyFreeze.exe as Administrator.
pause
