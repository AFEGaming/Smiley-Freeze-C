#include "Scanner.hpp"
#include "Process.hpp"
#include <thread>
#include <atomic>
#include <chrono>

namespace Core {
namespace Scanner {

    static std::atomic<bool> g_Running = false;
    static std::thread g_Thread;
    static std::set<DWORD> g_Cache;
    static std::mutex g_Mutex;

    void Loop(Config* config) {
        while (g_Running) {
            if (config->scan_enabled && config->whitelist_enabled) {
                std::map<std::string, DWORD> gui = Process::GetGuiProcesses();
                std::set<DWORD> newCache;
                
                for (const auto& exe : config->whitelist_exe) {
                    if (gui.count(exe)) {
                        newCache.insert(gui[exe]);
                    }
                }

                {
                    std::lock_guard<std::mutex> lock(g_Mutex);
                    g_Cache = newCache;
                }
            } else {
                {
                    std::lock_guard<std::mutex> lock(g_Mutex);
                    g_Cache.clear();
                }
            }

            // Sleep interval
            int ms = (int)(config->scan_interval * 1000);
            if (ms < 100) ms = 100;
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        }
    }

    void Start(Config& config) {
        if (g_Running) return;
        g_Running = true;
        g_Thread = std::thread(Loop, &config);
        g_Thread.detach();
    }

    void Stop() {
        g_Running = false;
        if (g_Thread.joinable()) g_Thread.join();
    }

    std::set<DWORD> GetWhitelistedPIDs() {
        std::lock_guard<std::mutex> lock(g_Mutex);
        return g_Cache;
    }

}
}
