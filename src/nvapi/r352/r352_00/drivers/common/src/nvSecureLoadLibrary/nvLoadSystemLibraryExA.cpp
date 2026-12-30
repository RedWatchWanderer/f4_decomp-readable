#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadSystemLibraryExW(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadSystemLibraryExA(const char* name, unsigned long flags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = CreateUnicodeStringFromAscii(name);
    if (!name || unicodeFilePath)
        hResult = nvLoadSystemLibraryExW(unicodeFilePath, flags);
    imp_LocalFree((void*)unicodeFilePath);
    return hResult;
}
