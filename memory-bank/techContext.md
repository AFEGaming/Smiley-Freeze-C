# Tech Context

## Technologies
-   **Language**: C++17
-   **Compiler**: GCC (MinGW-w64) 15.2.0
-   **Build System**: CMake 3.14+ (Compatible with newer versions) / Custom Batch Script
-   **GUI Framework**: Dear ImGui (Docking Branch)
-   **Graphics API**: DirectX 11
-   **OS APIs**: Win32 (User32, Kernel32, Psapi, Toolhelp32, Ntdll)
-   **Serialization**: nlohmann/json

## Development Setup
-   **Dependencies**:
    -   `thirdparty/imgui`: Source code for ImGui.
    -   `thirdparty/nlohmann`: Header-only JSON library.
    -   `src`: Application source.
-   **Build Scripts**:
    -   `compile.bat`: Quick compile for MinGW users (bypasses CMake configuration steps).
    -   `setup_deps.ps1`: Powershell script to fetch dependencies locally.

## Constraints
-   **Administrator Rights**: Mandatory for `OpenProcess` with `PROCESS_SUSPEND_RESUME` access rights on external processes.
-   **Blocking Input**: `GetAsyncKeyState` is used in a worker thread to capture hotkeys asynchronously without injecting hooks (which are often flagged by AV).
