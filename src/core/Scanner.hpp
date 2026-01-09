#pragma once
#include "Config.hpp"
#include <windows.h>
#include <mutex>
#include <set>

namespace Core {
    namespace Scanner {
        void Start(Config& config);
        void Stop();
        std::set<DWORD> GetWhitelistedPIDs();
    }
}
