#include "f4_common.h"
#include <stdio.h>

extern "C" __declspec(dllimport) char* __cdecl _tempnam(const char* dir, const char* prefix);
extern "C" __declspec(dllimport) errno_t __cdecl fopen_s(FILE** stream, const char* filename, const char* mode);

struct TempFileContext_141a16e60 {
    FILE* stream;
};

void* hkbInternal_allocateFile();

TempFileContext_141a16e60* hkbInternal_hksf_tmpfile()
{
    TempFileContext_141a16e60* context = (TempFileContext_141a16e60*)hkbInternal_allocateFile();
    char* name = _tempnam(0, 0);
    fopen_s(&context->stream, name, "wbD+");
    return context;
}
