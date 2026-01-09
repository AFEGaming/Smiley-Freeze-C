# SmileyFreeze - Project Brief

## Project Goal
Convert an existing Python/Tkinter process-freezing macro into a robust, clean, and safe native C++ desktop application using ImGui and Win32 APIs.

## Core Requirements
1.  **Process Suspension**: Ability to suspend/resume target processes (foreground or whitelisted) instantly.
2.  **Thread Control**: Advanced mode to enumerate and suspend specific threads within a process to simulate network lag or specific behaviors without freezing the entire application.
3.  **Modern GUI**: Replace Tkinter with a performant, dark-themed ImGui interface (DirectX 11 backend).
4.  **Behavior Parity**: Replicate exact behavior of the Python reference:
    -   Hold vs Toggle modes.
    -   Timeout logic (auto-resume).
    -   Whitelist scanning and adding running apps.
5.  **Build System**: Use CMake and MinGW-w64 for a portable Windows build without requiring Visual Studio.

## Safety & Ethics
-   **Educational Purpose**: The tool is designed to study process scheduling and Win32 kernel APIs (`NtSuspendProcess`, `SuspendThread`).
-   **Anti-Cheat Warning**: Users must be warned that this technique is detectable and should not be used in protected games (BattlEye, EAC, etc.).
-   **No Evasion**: The tool must not include features to hide itself or bypass protections.

## Success Criteria
-   `SmileyFreeze.exe` runs standalone.
-   UI matches the 750x400 layout of the Python prototype.
-   Freezing functionality works reliably on test apps (e.g. Notepad, Minecraft).
-   Code is clean, documented C++17.
