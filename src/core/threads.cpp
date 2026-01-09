#include "Threads.hpp"
#include <windows.h>
#include <string>

namespace Core {
namespace Threads {
    
    typedef HRESULT (WINAPI *pfnGetThreadDescription)(HANDLE, PWSTR*);

    std::string GetThreadDescription(DWORD threadId) {
        static pfnGetThreadDescription GetThreadDescriptionFunc = nullptr;
        static bool checksDone = false;

        if (!checksDone) {
            HMODULE kernel32 = GetModuleHandleA("Kernel32.dll");
            if (kernel32) {
                GetThreadDescriptionFunc = (pfnGetThreadDescription)GetProcAddress(kernel32, "GetThreadDescription");
            }
            checksDone = true;
        }

        std::string result = "";
        HANDLE hThread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, threadId);
        if (hThread) {
            if (GetThreadDescriptionFunc) {
                PWSTR data;
                if (SUCCEEDED(GetThreadDescriptionFunc(hThread, &data))) {
                    if (data) {
                        int len = WideCharToMultiByte(CP_UTF8, 0, data, -1, NULL, 0, NULL, NULL);
                        if (len > 0) {
                            result.resize(len - 1); // exclude null
                            WideCharToMultiByte(CP_UTF8, 0, data, -1, &result[0], len, NULL, NULL);
                        }
                        LocalFree(data);
                    }
                }
            }
            CloseHandle(hThread);
        }
        return result;
    }

}
}
