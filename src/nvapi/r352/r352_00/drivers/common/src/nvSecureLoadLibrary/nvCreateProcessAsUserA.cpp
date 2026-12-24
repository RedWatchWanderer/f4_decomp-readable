#include "f4_common.h"

struct HINSTANCE_14296c210;
struct SECURITY_ATTRIBUTES_14296c210;
struct STARTUPINFOA_14296c210;
struct PROCESS_INFORMATION_14296c210;

typedef int (__stdcall* CreateProcessAsUserA_14296c210)(void* hToken, const char* lpApplicationName,
    char* lpCommandLine, SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes,
    SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const char* lpCurrentDirectory, STARTUPINFOA_14296c210* lpStartupInfo,
    PROCESS_INFORMATION_14296c210* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c210* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c210* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t nvCreateProcessAsUserA_data[];                       // L"advapi32.dll"
extern HINSTANCE_14296c210* hModAdvapi32;                  // advapi32, loaded on first use
extern CreateProcessAsUserA_14296c210 pfnCreateProcessAsUserA;        // its CreateProcessAsUserA

// src: PC_PDB_2019 0x14296c210 (CreateProcessAsUserA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserA(void* hToken, const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes, SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296c210* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296c210* lpProcessInformation)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpApplicationName)
    {
        pszWideApplicationName = CreateUnicodeStringFromAscii(lpApplicationName);
    }
    if (lpCommandLine)
    {
        pszWideCommandLine = CreateUnicodeStringFromAscii(lpCommandLine);
    }

    if (!ValidateCreateProcessParameters(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (hModAdvapi32 == 0)
    {
        hModAdvapi32 = nvLoadSystemLibraryExW(nvCreateProcessAsUserA_data, 0);
        if (hModAdvapi32 == 0)
        {
            return 0;
        }
    }

    if (pfnCreateProcessAsUserA == 0)
    {
        pfnCreateProcessAsUserA = (CreateProcessAsUserA_14296c210)GetProcAddress(hModAdvapi32, "CreateProcessAsUserA");
        if (pfnCreateProcessAsUserA == 0)
        {
            return 0;
        }
    }

    return pfnCreateProcessAsUserA(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
