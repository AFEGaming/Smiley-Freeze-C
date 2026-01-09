#include "Hotkey.hpp"
#include "Freeze.hpp"
#include "Process.hpp"
#include "Scanner.hpp"
#include <thread>
#include <atomic>
#include <chrono>
#include <windows.h>

namespace Core {
namespace Hotkey {

    static std::atomic<bool> g_Running = false;
    static std::thread g_WorkerThread;
    
    // State
    static bool g_FreezeActive = false;
    static double g_FreezeStartTime = 0.0;
    static DWORD g_SelfPid = 0;

    static double GetTime() {
        return std::chrono::duration<double>(std::chrono::high_resolution_clock::now().time_since_epoch()).count();
    }

    void ApplyFreeze(bool state, Config& config) {
        g_FreezeActive = state;
        if (state) {
            g_FreezeStartTime = GetTime();
        }

        // 1. Whitelist (Cached)
        std::set<DWORD> targetPids = Scanner::GetWhitelistedPIDs();

        // 2. Foreground
        DWORD fg = Process::GetForegroundPID(g_SelfPid);
        if (fg != 0) {
            targetPids.insert(fg);
        }

        // Execute
        for (DWORD pid : targetPids) {
            if (state) {
                if (config.thread_mode) {
                    std::string exeName = Process::GetProcessName(pid);
                    if (config.thread_targets.count(exeName) && !config.thread_targets[exeName].empty()) {
                         Freeze::SuspendThreads(pid, config.thread_targets[exeName]);
                    } else {
                         Freeze::SuspendProcess(pid);
                    }
                } else {
                    Freeze::SuspendProcess(pid);
                }
            } else {
                 if (config.thread_mode) {
                    std::string exeName = Process::GetProcessName(pid);
                    if (config.thread_targets.count(exeName) && !config.thread_targets[exeName].empty()) {
                         Freeze::ResumeThreads(pid, config.thread_targets[exeName]);
                    } else {
                         Freeze::ResumeProcess(pid);
                    }
                } else {
                    Freeze::ResumeProcess(pid);
                }
            }
        }
    }

    void WorkerLoop(Config* config) {
        g_SelfPid = GetCurrentProcessId();
        bool lastPressed = false;

        const int KEY = VK_NUMPAD3; 

        while (g_Running) {
            bool pressed = (GetAsyncKeyState(KEY) & 0x8000) != 0;

            if (config->toggle_mode) {
                if (pressed && !lastPressed) {
                    ApplyFreeze(!g_FreezeActive, *config);
                }
            } else {
                if (pressed && !g_FreezeActive) {
                    ApplyFreeze(true, *config);
                } else if (!pressed && g_FreezeActive) {
                    ApplyFreeze(false, *config);
                }

                if (g_FreezeActive && config->timeout_enabled && pressed) {
                    if (GetTime() - g_FreezeStartTime >= config->timeout_seconds) {
                        ApplyFreeze(false, *config);
                        std::this_thread::sleep_for(std::chrono::milliseconds(50));
                        ApplyFreeze(true, *config);
                    }
                }
            }

            lastPressed = pressed;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        if (g_FreezeActive) {
            ApplyFreeze(false, *config);
        }
    }

    void Start(Config& config) {
        if (g_Running) return;
        g_Running = true;
        Freeze::Init();
        Scanner::Start(config); 
        g_WorkerThread = std::thread(WorkerLoop, &config);
        g_WorkerThread.detach();
    }

    void Stop() {
        g_Running = false;
        Scanner::Stop();
        if (g_WorkerThread.joinable()) {
            g_WorkerThread.join();
        }
    }

}
}
