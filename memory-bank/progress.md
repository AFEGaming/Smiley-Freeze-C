# Progress

## Status: Polishing / Verification

| Feature | Status | Notes |
| :--- | :--- | :--- |
| **Core Architecture** | ✅ Completed | CMake + MinGW layout established. |
| **GUI Implementation** | ✅ Completed | ImGui 750x400 window fully functional. |
| **Process Freezing** | ✅ Completed | Uses `NtSuspendProcess` for atomic freeze. |
| **Thread Control** | ✅ Completed | UI for identifying and selecting threads works. |
| **Configuration** | ✅ Completed | Saves/Loads `config.json` correctly. |
| **Hotkey Logic** | ✅ Completed | Async poll on secondary thread. |
| **Build System** | ✅ Completed | `compile.bat` and CMake provided. |

## Known Issues
-   None currently reported (Build is successful).

## Roadmap
-   [x] Initial Port
-   [x] Feature Parity
-   [x] Build Scripts
-   [ ] (Optional) Icon and Resource embedding (RC file).
-   [ ] (Optional) CI/CD setup.
