#include "f4_common.h"

struct HINSTANCE_14296b800;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) HINSTANCE_14296b800* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Resolves the module name to the LocalAlloc'd full path LoadLibraryEx would load
wchar_t* ResolveLibraryPath(const wchar_t* pszFileName, unsigned long dwFlags);
// Opens the file so it cannot be replaced while it is checked and loaded
void* LockFileForGenericReadAccess(const wchar_t* pszPath);
// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure(const wchar_t* pszFileName, unsigned long dwError);

// src: PC_PDB_2019 0x14296b800 (loads a module only when its file is signed, optionally by NVIDIA)
extern "C" HINSTANCE_14296b800* __cdecl nvLoadSignedLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags, int bRequireNvidiaSigner)
{
    wchar_t* pszWideFileName = 0;
    void* hLockedFile = (void*)-1;
    HINSTANCE_14296b800* hResult = 0;

    SetLastError(0);

    pszWideFileName = ResolveLibraryPath(pszFileName, dwFlags);
    if (pszWideFileName == 0)
    {
        if (GetLastError() != 0x20)
        {
            SetLastError(0x7e);
        }
    }
    else
    {
        hLockedFile = LockFileForGenericReadAccess(pszWideFileName);
        if (hLockedFile == (void*)-1)
        {
            LocalFree(pszWideFileName);
            SetLastError(0x20);
        }
        else
        {
            int ret;
            int nvSigned = 0;

            ret = nvVerifyFileSignatureW(pszWideFileName, bRequireNvidiaSigner ? &nvSigned : 0);
            if (ret && bRequireNvidiaSigner && !nvSigned)
            {
                SetLastError(0x80092009);
                ret = 0;
            }

            if (ret || OverrideSignatureVerificationFailure(pszWideFileName, GetLastError()))
            {
                hResult = LoadLibraryExW(pszWideFileName, 0, dwFlags & 0xffffe0f7);
            }

            LocalFree(pszWideFileName);

            if (hLockedFile != 0 && hLockedFile != (void*)-1)
            {
                unsigned long dwError = GetLastError();
                CloseHandle(hLockedFile);
                hLockedFile = (void*)-1;
                SetLastError(dwError);
            }
        }
    }

    return hResult;
}
