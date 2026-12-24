#include "f4_common.h"

struct HINSTANCE_14296c0e0;
struct SECURITY_ATTRIBUTES_14296c0e0;
struct STARTUPINFOW_14296c0e0;
struct PROCESS_INFORMATION_14296c0e0;

typedef int (__stdcall* CreateProcessAsUserW_14296c0e0)(void* hToken, const wchar_t* lpApplicationName,
    wchar_t* lpCommandLine, SECURITY_ATTRIBUTES_14296c0e0* lpProcessAttributes,
    SECURITY_ATTRIBUTES_14296c0e0* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const wchar_t* lpCurrentDirectory, STARTUPINFOW_14296c0e0* lpStartupInfo,
    PROCESS_INFORMATION_14296c0e0* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c0e0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c0e0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t nvCreateProcessAsUserW_data[];                       // L"advapi32.dll"
extern HINSTANCE_14296c0e0* hModAdvapi32;                  // advapi32, loaded on first use
extern CreateProcessAsUserW_14296c0e0 pfnCreateProcessAsUserW;        // its CreateProcessAsUserW

// src: PC_PDB_2019 0x14296c0e0 (CreateProcessAsUserW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserW(void* hToken, const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296c0e0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296c0e0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296c0e0* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296c0e0* lpProcessInformation)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters(lpApplicationName, lpCommandLine, dwSecureFlags))
    {
        return 0;
    }

    if (hModAdvapi32 == 0)
    {
        hModAdvapi32 = nvLoadSystemLibraryExW(nvCreateProcessAsUserW_data, 0);
        if (hModAdvapi32 == 0)
        {
            return 0;
        }
    }

    if (pfnCreateProcessAsUserW == 0)
    {
        pfnCreateProcessAsUserW = (CreateProcessAsUserW_14296c0e0)GetProcAddress(hModAdvapi32, "CreateProcessAsUserW");
        if (pfnCreateProcessAsUserW == 0)
        {
            return 0;
        }
    }

    return pfnCreateProcessAsUserW(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
