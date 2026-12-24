#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadLibraryFromTrustedLocationExW_nvSecureLoadLibrary(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadLibraryFromTrustedLocationExA(const char* name, uint32_t flags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFilePath)
        hResult = nvLoadLibraryFromTrustedLocationExW_nvSecureLoadLibrary(unicodeFilePath, flags);
    imp_LocalFree((void*)unicodeFilePath);
    return hResult;
}
