#pragma once
#include <string>
#include <vector>
#include <map>
#include <windows.h>
#include <cstdint>

namespace Core {
    namespace Process {
        // Get the PID of the foreground window (ignoring our own PID)
        DWORD GetForegroundPID(DWORD self_pid);

        // Get map of {ExeName -> PID} for all visible windows with titles
        std::map<std::string, DWORD> GetGuiProcesses();

        // Get list of thread IDs for a given process
        std::vector<uint32_t> GetThreads(DWORD pid);

        // Get the executable name from a PID
        std::string GetProcessName(DWORD pid);
    }
}
