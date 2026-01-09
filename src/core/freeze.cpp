#include "Freeze.hpp"
#include "Process.hpp"
#include <iostream>
#include <set>
#include <vector>
#include <windows.h>
#include <cstdint>

namespace Core {
namespace Freeze {

    typedef LONG (NTAPI *pfnNtSuspendProcess)(HANDLE ProcessHandle);
    typedef LONG (NTAPI *pfnNtResumeProcess)(HANDLE ProcessHandle);

    static pfnNtSuspendProcess NtSuspendProcess = nullptr;
    static pfnNtResumeProcess NtResumeProcess = nullptr;

    // Track suspended PIDs to prevent duplicates/leaks
    static std::set<DWORD> g_SuspendedPIDs;

    void Init() {
        HMODULE hNtDll = GetModuleHandleA("ntdll.dll");
        if (hNtDll) {
            NtSuspendProcess = (pfnNtSuspendProcess)GetProcAddress(hNtDll, "NtSuspendProcess");
            NtResumeProcess = (pfnNtResumeProcess)GetProcAddress(hNtDll, "NtResumeProcess");
        }
    }

    void SuspendThreads(DWORD pid, const std::vector<uint32_t>& threadIds) {
        for (uint32_t tid : threadIds) {
            HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, (DWORD)tid);
            if (hThread) {
                ::SuspendThread(hThread);
                CloseHandle(hThread);
            }
        }
    }

    void ResumeThreads(DWORD pid, const std::vector<uint32_t>& threadIds) {
        for (uint32_t tid : threadIds) {
            HANDLE hThread = OpenThread(THREAD_SUSPEND_RESUME, FALSE, (DWORD)tid);
            if (hThread) {
                ::ResumeThread(hThread);
                CloseHandle(hThread);
            }
        }
    }

    void SuspendProcess(DWORD pid) {
        if (pid == 0) return;

        // Use NtSuspendProcess for best performance if available
        if (NtSuspendProcess) {
            HANDLE hProcess = OpenProcess(PROCESS_SUSPEND_RESUME, FALSE, pid);
            if (hProcess) {
                NtSuspendProcess(hProcess);
                CloseHandle(hProcess);
                g_SuspendedPIDs.insert(pid);
                return;
            }
        }

        // Fallback: Suspend all threads
        std::vector<uint32_t> threads = Process::GetThreads(pid);
        SuspendThreads(pid, threads);
        g_SuspendedPIDs.insert(pid);
    }

    void ResumeProcess(DWORD pid) {
        if (pid == 0) return;

        if (NtResumeProcess) {
            HANDLE hProcess = OpenProcess(PROCESS_SUSPEND_RESUME, FALSE, pid);
            if (hProcess) {
                NtResumeProcess(hProcess);
                CloseHandle(hProcess);
                g_SuspendedPIDs.erase(pid);
                return;
            }
        }

        // Fallback
        std::vector<uint32_t> threads = Process::GetThreads(pid);
        ResumeThreads(pid, threads);
        g_SuspendedPIDs.erase(pid);
    }

    void Cleanup() {
        // Resume all known suspended PIDs on exit
        for (DWORD pid : g_SuspendedPIDs) {
            ResumeProcess(pid);
        }
        g_SuspendedPIDs.clear();
    }

}
}
