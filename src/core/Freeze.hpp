#pragma once
#include <vector>
#include <windows.h>
#include <set>
#include <cstdint>

namespace Core {
    namespace Freeze {
        void Init();
        
        // Universal Suspend/Resume (tries optimization, falls back to threads)
        void SuspendProcess(DWORD pid);
        void ResumeProcess(DWORD pid);

        // Suspend specific threads only
        void SuspendThreads(DWORD pid, const std::vector<uint32_t>& threadIds);

        // Resume specific threads only
        void ResumeThreads(DWORD pid, const std::vector<uint32_t>& threadIds);

        // Ensure all suspended processes are resumed (call on exit)
        void Cleanup();
    }
}
