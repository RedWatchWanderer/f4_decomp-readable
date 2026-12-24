#include <stddef.h>

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t cb);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" wchar_t* __cdecl wcstok(wchar_t* psz, const wchar_t* pszDelimiters);   // the statically linked CRT copy

int StartsWithChar(const wchar_t* psz, wchar_t ch);
// Is the module name a full path?
int ContainsAbsolutePath(const wchar_t* pszFileName);
// Does the module lie in a trusted location?
int IsTrustedLocation(const wchar_t* pszFileName);
// Is the file signed (optionally by NVIDIA)?
int VerifySignature(const wchar_t* pszFileName, unsigned long dwSecureFlags);

extern const wchar_t Delimiter_2[];   // L"\""
extern const wchar_t ValidateCreateProcessParameters_data[];   // L" "

// src: reasoned name (nvapi secure-load helpers: may the executable named by these process arguments be started?)
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags)
{
    wchar_t* cmdLine = 0;
    wchar_t* pszExecutable = 0;
    int ret = 0;
    unsigned long error = 0;
    size_t cbSize = 0;

    SetLastError(0);

    pszExecutable = (wchar_t*)lpApplicationName;
    if (lpApplicationName == 0)
    {
        if (lpCommandLine == 0)
        {
            SetLastError(0x57);
            return ret;
        }

        cbSize = (wcslen(lpCommandLine) + 1) * sizeof(wchar_t);
        cmdLine = (wchar_t*)LocalAlloc(0x40, cbSize);
        if (cmdLine == 0)
        {
            return ret;
        }

        memcpy(cmdLine, lpCommandLine, cbSize);
        if (StartsWithChar(cmdLine, 0x22))
        {
            pszExecutable = wcstok(cmdLine, Delimiter_2);
        }
        else
        {
            pszExecutable = wcstok(cmdLine, ValidateCreateProcessParameters_data);
        }
    }

    if (pszExecutable == 0)
    {
        LocalFree(cmdLine);
        SetLastError(0x57);
        return ret;
    }

    if (!ContainsAbsolutePath(pszExecutable))
    {
        LocalFree(cmdLine);
        SetLastError(0xa0);
        return ret;
    }

    if (IsTrustedLocation(pszExecutable))
    {
        LocalFree(cmdLine);
        return 1;
    }

    ret = VerifySignature(pszExecutable, dwSecureFlags);
    if (!ret)
    {
        error = GetLastError();
    }

    LocalFree(cmdLine);

    if (!ret)
    {
        SetLastError(error);
    }

    return ret;
}
