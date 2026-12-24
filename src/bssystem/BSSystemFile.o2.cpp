// Functions of bssystem/BSSystemFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141b46f50
namespace ns_BSSystemFile_ctor_BSSystemFile {
struct Packed
{
    uint32_t flags;         // 0x00

    Packed* BSSystemFile_ctor_BSSystemFile(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo);
};

uint32_t BSSystemFile_DoOpen(Packed* self, void* a, uint32_t b, uint32_t c, void* d);

Packed* Packed::BSSystemFile_ctor_BSSystemFile(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo)
{
    flags = ((hi << 1) | lo) << 30;
    uint32_t value = BSSystemFile_DoOpen(this, a, b, c, d);
    flags = (flags & 0x80000000) | value;
    return this;
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile

// @f4 0x141b46fa0
namespace ns_BSSystemFile_dtor {
void BSSystemFile_DoClose();

void BSSystemFile_dtor(void)
{
    BSSystemFile_DoClose();
    return;
}
}   // namespace ns_BSSystemFile_dtor

// @f4 0x141b46fb0
namespace ns_BSSystemFile_SetErrorCallback {
extern void* BSSystemFile_spErrorCallback;

void BSSystemFile_SetErrorCallback(void* rcx)
{
    BSSystemFile_spErrorCallback = rcx;
}
}   // namespace ns_BSSystemFile_SetErrorCallback

// @f4 0x141b46fc0
namespace ns_BSSystemFile_InvokeErrorCallback {
// The process-wide critical section.  src: reasoned name
extern "C" char ErrorCallbackLock[];

// The installed dispatch handler, if any.  src: reasoned name
extern "C" bool (*BSSystemFile_spErrorCallback)(void* self, uint32_t first, uint32_t second);

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lock);

// Runs the installed handler under the process lock; the default is success.
// src: reasoned name
bool Dispatch(void* self, uint32_t first, uint32_t second)
{
    EnterCriticalSection(ErrorCallbackLock);

    bool handled;
    if (BSSystemFile_spErrorCallback != NULL)
        handled = BSSystemFile_spErrorCallback(self, first, second);
    else
        handled = true;

    LeaveCriticalSection(ErrorCallbackLock);
    return handled;
}
}   // namespace ns_BSSystemFile_InvokeErrorCallback

// @f4 0x142bfdd50
namespace ns_atexit_ErrorCallbackLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION ErrorCallbackLock;

void atexit_ErrorCallbackLock()
{
    DeleteCriticalSection(&ErrorCallbackLock);
}
}   // namespace ns_atexit_ErrorCallbackLock
