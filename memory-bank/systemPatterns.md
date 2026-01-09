# System Patterns

## Architecture
The application follows a standard Native Desktop Game/Tool architecture:

```mermaid
graph TD
    Main[Main Entry (WinMain)] --> GUI[ImGui Implementation]
    Main --> Core[Core Logic]
    
    subgraph Core Logic
        Config[Config Manager]
        Hotkey[Hotkey Worker Thread]
        Scanner[Whitelist Scanner Thread]
        Freeze[Freeze Controller]
        Process[Process/Thread Enumerator]
    end

    GUI -->|Reads/Writes| Config
    GUI -->|Polls| Process
    GUI -->|Triggers| Freeze
    
    Hotkey -->|Polls Numpad3| Freeze
    Hotkey -->|Reads| Config
    
    Scanner -->|Updates| WhitelistCache
    Hotkey -->|Reads| WhitelistCache
```

## Key Technical Decisions
1.  **ImGui + DX11**: Chosen for low overhead, immediate mode rendering (easy state synchronization), and modern look.
2.  **MinGW-w64**: Chosen as the toolchain to allow building on standard Windows environments without strict VS dependency.
3.  **NtSuspendProcess**: We dynamically load this undocumented API from `ntdll.dll` because standard `SuspendThread` iteration is slow and not atomic (process can crash if partially suspended). All generic "suspend process" calls use this.
4.  **JSON Config**: `nlohmann/json` is used for human-readable configuration persistence.

## Component Relationships
-   **Src/Core**: Contains all business logic (OS interaction).
-   **Src/Gui**: Contains the layout and rendering code.
-   **Main**: Glues them together; runs the main message pump.
