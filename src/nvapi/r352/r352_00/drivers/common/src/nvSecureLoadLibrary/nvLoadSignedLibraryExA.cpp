#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char*);
HMODULE __stdcall nvLoadSignedLibraryExW_nvSecureLoadLibrary(const wchar_t*, uint32_t, int);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

HMODULE nvLoadSignedLibraryExA(const char* name, uint32_t flags, int signatureFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFileName)
        hResult = nvLoadSignedLibraryExW_nvSecureLoadLibrary(unicodeFileName, flags, signatureFlags);
    LocalFree(const_cast<wchar_t*>(unicodeFileName));
    return hResult;
}
