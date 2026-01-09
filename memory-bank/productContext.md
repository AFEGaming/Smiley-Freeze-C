# Product Context

## Why exist?
The original Python version was a useful prototype but suffered from:
-   Dependency overhead (Python runtime).
-   Performance jitter (GC pauses affecting freeze timing).
-   Lack of fine-grained thread control.
The C++ version aims to provide a "native", low-latency, and professional-grade tool for this specific task.

## User Experience
-   **Simplicity**: A clean, 3-column UI (Settings | Advanced | Whitelist).
-   **Responsiveness**: Instant freeze activation (Numpad 3) with no delay.
-   **Transparency**: Clear indicators of what is being frozen and risks involved (Thread Mode warnings).
-   **zero-config**: Works out of the box with defaults, but remembers changes via `config.json`.

## Problems Solved
-   **Network/Physics Testing**: Developers/researchers can pause specific game logic (physics threads) to inspect state or test network resilience (packet loss simulation via thread suspension).
-   **Process Control**: Pausing resource-heavy applications temporarily to free up system resources.
