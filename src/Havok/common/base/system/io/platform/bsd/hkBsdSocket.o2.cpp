// Functions of Havok/common/base/system/io/platform/bsd/hkBsdSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x141a61070
namespace ns_IsWindowsVersionOrGreater {
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef unsigned long long ULONGLONG;
typedef int BOOL;

struct OSVERSIONINFOEXW
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    wchar_t szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
};

extern "C" __declspec(dllimport) ULONGLONG __stdcall VerSetConditionMask(ULONGLONG ConditionMask, DWORD TypeMask, BYTE Condition);
extern "C" __declspec(dllimport) BOOL __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW* lpVersionInformation, DWORD dwTypeMask, ULONGLONG dwlConditionMask);

namespace {
// src: PC_PDB_2019 0x141a61070
bool IsWindowsVersionOrGreater(unsigned short wMajorVersion, unsigned short wMinorVersion, unsigned short wServicePackMajor)
{
    OSVERSIONINFOEXW osvi = { sizeof(osvi), 0, 0, 0, 0, { 0 }, 0, 0 };
    ULONGLONG const dwlConditionMask = VerSetConditionMask(
        VerSetConditionMask(
            VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
    osvi.dwMajorVersion = wMajorVersion;
    osvi.dwMinorVersion = wMinorVersion;
    osvi.wServicePackMajor = wServicePackMajor;
    return VerifyVersionInfoW(&osvi, 0x23, dwlConditionMask) != 0;
}
}
}   // namespace ns_IsWindowsVersionOrGreater
