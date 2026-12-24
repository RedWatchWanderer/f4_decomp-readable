// Functions of gamebryo/corelibs/nisystem/win32/NiSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x1429717a0
namespace ns_NiGetCurrentTimeInSec {
extern bool bFirst_NiSystem;
extern LARGE_INTEGER freq_NiSystem;
extern LARGE_INTEGER initial_NiSystem;

// Seconds since the first call (the counter's start is taken then).
float NiGetCurrentTimeInSec()
{
    if (bFirst_NiSystem) {
        QueryPerformanceFrequency(&freq_NiSystem);
        QueryPerformanceCounter(&initial_NiSystem);
        bFirst_NiSystem = false;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return static_cast<float>(static_cast<double>(now.QuadPart - initial_NiSystem.QuadPart) / static_cast<double>(freq_NiSystem.QuadPart));
}
}   // namespace ns_NiGetCurrentTimeInSec

// @f4 0x142971810
namespace ns_NiStandardizeFilePath {
void NiStandardizeFilePath(char* path)
{
    if (path)
    {
        size_t length = strlen(path);
        size_t out = 0;
        bool previousSlash = false;
        for (size_t index = 0; index < length; ++index)
        {
            char current = path[index];
            char separator = current == '/' ? '\\' : current;
            bool isSlash = separator == '\\';
            if (!isSlash || !previousSlash || index <= 1)
            {
                path[out++] = separator;
                previousSlash = isSlash;
            }
        }
        path[out] = 0;
    }
}
}   // namespace ns_NiStandardizeFilePath
