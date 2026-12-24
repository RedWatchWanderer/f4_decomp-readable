#include <stddef.h>

struct OSVERSIONINFOEXW_14296cb90 {
    unsigned long dwOSVersionInfoSize;
    unsigned long dwMajorVersion;
    unsigned long dwMinorVersion;
    unsigned long dwBuildNumber;
    unsigned long dwPlatformId;
    wchar_t szCSDVersion[128];
    unsigned short wServicePackMajor;
    unsigned short wServicePackMinor;
    unsigned short wSuiteMask;
    unsigned char wProductType;
    unsigned char wReserved;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall VerSetConditionMask(unsigned __int64 ConditionMask, unsigned long TypeMask, unsigned char Condition);
extern "C" __declspec(dllimport) int __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW_14296cb90* lpVersionInformation, unsigned long dwTypeMask, unsigned __int64 dwlConditionMask);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFullPathNameW(const wchar_t* lpFileName, unsigned long nBufferLength, wchar_t* lpBuffer, wchar_t** lpFilePart);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" int __cdecl _wcsnicmp(const wchar_t* psz1, const wchar_t* psz2, size_t cch);   // the statically linked CRT copy

// The LocalAlloc'd path of a shell folder (by CSIDL), using the shell32 entry points cached in apCache
wchar_t* CreateSHFolderFilePath_nvSecureLoadLibrary(int nFolder, void* apCache);

extern OSVERSIONINFOEXW_14296cb90 osVersionInfo;   // Windows 7 SP0, filled on first use
extern int bTrustAnyLocation;                          // 1 when the system is older than Windows 7
extern void* szFilePath_2;                        // shell32 entry points for CreateSHFolderFilePath_nvSecureLoadLibrary

// src: reasoned name (nvapi secure-load helpers: does the file lie under the Windows or Program Files folders?)
int IsTrustedLocation(const wchar_t* pszFileName)
{
    unsigned long cchFullPath = 0;
    unsigned long cchRet = 0;
    wchar_t* pszExpanded = 0;
    wchar_t* pszDir = 0;
    int bIsTrusted = 0;
    int rgFolders[3] = { 0x24, 0x26, 0x2a };
    int nFolders = 3;
    int i = 0;

    if (osVersionInfo.dwOSVersionInfoSize == 0)
    {
        unsigned __int64 dwlConditionMask = VerSetConditionMask(VerSetConditionMask(VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
        osVersionInfo.dwOSVersionInfoSize = sizeof(osVersionInfo);
        osVersionInfo.dwMajorVersion = 6;
        osVersionInfo.dwMinorVersion = 1;
        osVersionInfo.wServicePackMajor = 0;
        bTrustAnyLocation = VerifyVersionInfoW(&osVersionInfo, 0x23, dwlConditionMask) ? 0 : 1;
    }

    if (bTrustAnyLocation)
    {
        return 1;
    }

    if (pszFileName == 0)
    {
        // nothing to check
    }
    else
    {
        cchFullPath = GetFullPathNameW(pszFileName, 0, 0, 0);
        if (cchFullPath == 0)
        {
            // the path cannot be resolved
        }
        else
        {
            pszExpanded = (wchar_t*)LocalAlloc(0x40, cchFullPath * sizeof(wchar_t));
            if (pszExpanded == 0)
            {
                // out of memory
            }
            else
            {
                cchRet = GetFullPathNameW(pszFileName, cchFullPath, pszExpanded, 0);
                if (cchFullPath <= cchRet)
                {
                    // the path changed between the two calls
                }
                else
                {
                    for (i = 0; i < nFolders; i++)
                    {
                        pszDir = CreateSHFolderFilePath_nvSecureLoadLibrary(rgFolders[i], &szFilePath_2);
                        if (pszDir == 0)
                        {
                            break;
                        }

                        bIsTrusted = _wcsnicmp(pszExpanded, pszDir, wcslen(pszDir)) ? 0 : 1;
                        if (bIsTrusted)
                        {
                            break;
                        }

                        LocalFree(pszDir);
                        pszDir = 0;
                    }
                }
            }
        }
    }


    LocalFree(pszDir);
    LocalFree(pszExpanded);
    return bIsTrusted;
}
