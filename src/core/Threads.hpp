#pragma once
#include <windows.h>
#include <string>
#include <map>

namespace Core {
    namespace Threads {
        // specific utility to get thread description/name
        // useful for identifying "Physics" vs "Network" threads
        std::string GetThreadDescription(DWORD threadId);
    }
}
