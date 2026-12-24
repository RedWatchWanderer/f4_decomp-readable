#include "f4_common.h"

struct HINSTANCE_14296c3c0;
struct HWND_14296c3c0;

typedef HINSTANCE_14296c3c0* (__stdcall* ShellExecuteA_14296c3c0)(HWND_14296c3c0* hwnd, const char* lpOperation,
    const char* lpFile, const char* lpParameters, const char* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c3c0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c3c0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t nvShellExecuteA_data[];                    // L"shell32.dll"
extern HINSTANCE_14296c3c0* hModShell32;               // shell32, loaded on first use
extern ShellExecuteA_14296c3c0 pfnShellExecuteA;            // its ShellExecuteA

// src: PC_PDB_2019 0x14296c3c0 (ShellExecuteA after the secure-load checks)
extern "C" HINSTANCE_14296c3c0* __cdecl nvShellExecuteA(HWND_14296c3c0* hwnd, const char* lpOperation, const char* lpFile,
    const char* lpParameters, const char* lpDirectory, int nShowCmd, unsigned long dwSecureFlags)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpFile)
    {
        pszWideApplicationName = CreateUnicodeStringFromAscii(lpFile);
    }
    if (lpParameters)
    {
        pszWideCommandLine = CreateUnicodeStringFromAscii(lpParameters);
    }

    if (!ValidateCreateProcessParameters(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (hModShell32 == 0)
    {
        hModShell32 = nvLoadSystemLibraryExW(nvShellExecuteA_data, 0);
        if (hModShell32 == 0)
        {
            return 0;
        }
    }

    if (pfnShellExecuteA == 0)
    {
        pfnShellExecuteA = (ShellExecuteA_14296c3c0)GetProcAddress(hModShell32, "ShellExecuteA");
        if (pfnShellExecuteA == 0)
        {
            return 0;
        }
    }

    return pfnShellExecuteA(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
