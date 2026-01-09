#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include <string>
#include <windows.h>
#include <mutex>

// A simple Dummy Game to test Thread Suspension
// simualtes 3 threads: Render (Main), Physics, Network

std::atomic<bool> g_Running(true);
std::mutex g_IoMutex;

void Log(const std::string& component, int tick) {
    std::lock_guard<std::mutex> lock(g_IoMutex);
    std::cout << "[" << component << "] Tick: " << tick << std::endl;
}

// Helper to name threads for easier ID in debugger (Windows 10+)
void SetThreadName(DWORD threadId, const char* threadName) {
    // This uses the SetThreadDescription API available in recent Windows 10 versions
    typedef HRESULT (WINAPI *SetThreadDescription)(HANDLE, PCWSTR);
    static SetThreadDescription SetThreadDescriptionFunc = nullptr;
    if (!SetThreadDescriptionFunc) {
        HMODULE kernel32 = GetModuleHandleA("Kernel32.dll");
        if (kernel32) SetThreadDescriptionFunc = (SetThreadDescription)GetProcAddress(kernel32, "SetThreadDescription");
    }

    if (SetThreadDescriptionFunc) {
        HANDLE hThread = OpenThread(THREAD_SET_LIMITED_INFORMATION, FALSE, threadId);
        if (hThread) {
            int len = MultiByteToWideChar(CP_UTF8, 0, threadName, -1, NULL, 0);
            std::wstring wname(len, 0);
            MultiByteToWideChar(CP_UTF8, 0, threadName, -1, &wname[0], len);
            SetThreadDescriptionFunc(hThread, wname.c_str());
            CloseHandle(hThread);
        }
    }
}

void PhysicsLoop() {
    SetThreadName(GetCurrentThreadId(), "Physics Thread");
    int tick = 0;
    while(g_Running) {
        Log("Physics", tick++);
        // Physics runs at 60Hz approx
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void NetworkLoop() {
    SetThreadName(GetCurrentThreadId(), "Network Thread");
    int tick = 0;
    while(g_Running) {
        Log("Network", tick++);
        // Network "heartbeat" at 10Hz
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    SetConsoleTitleA("SmileyFreeze Test Harness (Dummy Game)");
    std::cout << "Starting Test Harness..." << std::endl;
    std::cout << "Main Thread ID: " << GetCurrentThreadId() << std::endl;

    std::thread tPhysics(PhysicsLoop);
    std::thread tNetwork(NetworkLoop);

    std::cout << "Physics Thread ID: " << tPhysics.get_id() << std::endl;
    std::cout << "Network Thread ID: " << tNetwork.get_id() << std::endl;
    std::cout << "Running... Press ENTER to exit." << std::endl;

    // Main "Render" Loop
    int tick = 0;
    while(g_Running) {
        // Log("Render", tick++);
        // Check for enter key non-blocking (simple hack)
        if (GetConsoleWindow() == GetForegroundWindow()) {
            if (GetAsyncKeyState(VK_RETURN) & 0x8000) {
                g_Running = false;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(33)); // ~30fps
    }

    tPhysics.join();
    tNetwork.join();
    return 0;
}
