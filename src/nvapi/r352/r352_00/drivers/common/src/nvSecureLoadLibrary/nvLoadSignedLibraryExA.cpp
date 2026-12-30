#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char*);
HMODULE __stdcall nvLoadSignedLibraryExW(const wchar_t*, uint32_t, int);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

HMODULE nvLoadSignedLibraryExA(const char* name, unsigned long flags, int signatureFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFileName)
        hResult = nvLoadSignedLibraryExW(unicodeFileName, flags, signatureFlags);
    LocalFree(const_cast<wchar_t*>(unicodeFileName));
    return hResult;
}
