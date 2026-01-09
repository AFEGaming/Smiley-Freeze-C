#include "Process.hpp"
#include <tlhelp32.h>
#include <psapi.h>
#include <algorithm>

namespace Core {
namespace Process {

    // Helper to check if a window is visible and has a title
    struct EnumData {
        std::map<std::string, DWORD> results;
    };

    static BOOL CALLBACK EnumWindowsCallback(HWND hwnd, LPARAM lParam) {
        if (IsWindowVisible(hwnd) && GetWindowTextLengthA(hwnd) > 0) {
            DWORD pid;
            GetWindowThreadProcessId(hwnd, &pid);
            
            // Get Process Name
            HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
            if (hProcess) {
                char buffer[MAX_PATH];
                if (GetModuleBaseNameA(hProcess, NULL, buffer, MAX_PATH)) {
                    EnumData* data = reinterpret_cast<EnumData*>(lParam);
                    std::string exe = buffer;
                    // Python logic: result[exe] = pid. This overwrites duplicates with the last one found.
                    data->results[exe] = pid; 
                }
                CloseHandle(hProcess);
            }
        }
        return TRUE;
    }

    DWORD GetForegroundPID(DWORD self_pid) {
        HWND hwnd = GetForegroundWindow();
        if (!hwnd) return 0;
        DWORD pid;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == self_pid) return 0;
        return pid;
    }

    std::map<std::string, DWORD> GetGuiProcesses() {
        EnumData data;
        EnumWindows(EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
        return data.results;
    }

    std::vector<uint32_t> GetThreads(DWORD pid) {
        std::vector<uint32_t> threads;
        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (hSnap != INVALID_HANDLE_VALUE) {
            THREADENTRY32 te;
            te.dwSize = sizeof(te);
            if (Thread32First(hSnap, &te)) {
                do {
                    if (te.th32OwnerProcessID == pid) {
                        threads.push_back(te.th32ThreadID);
                    }
                } while (Thread32Next(hSnap, &te));
            }
            CloseHandle(hSnap);
        }
        return threads;
    }

    std::string GetProcessName(DWORD pid) {
        std::string name = "";
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (hProcess) {
            char buffer[MAX_PATH];
            if (GetModuleBaseNameA(hProcess, NULL, buffer, MAX_PATH)) {
                name = buffer;
            }
            CloseHandle(hProcess);
        }
        return name;
    }
}
}
