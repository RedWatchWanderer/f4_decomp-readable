// Functions of crt/eh/ehvecdtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <windows.h>

static const DWORD EH_EXCEPTION_NUMBER = 0xe06d7363;    // code of a C++ exception: 'msc' | 0xe0000000

__declspec(noreturn) void terminate();

// @f4 0x142937308  VC/crt_bld/self_64_amd64/crt/prebuild/eh/ehvecdtr.cpp:89
// A destructor that throws while an array is being destroyed because of an exception ends the program.
// src: PC_PDB_2019 0x142937308
static int ArrayUnwindFilter(EXCEPTION_POINTERS* pExPtrs)
{
    EXCEPTION_RECORD* pExcept = pExPtrs->ExceptionRecord;

    switch (pExcept->ExceptionCode)
    {
    case EH_EXCEPTION_NUMBER:
        terminate();
    default:
        return EXCEPTION_CONTINUE_SEARCH;
    }
}

// @f4 0x142937324  VC/crt_bld/self_64_amd64/crt/prebuild/eh/ehvecdtr.cpp:112
// Destroys the count elements before ptr, the last one first.
// src: PC_PDB_2019 0x142937324
void __ArrayUnwind(void* ptr, size_t size, int count, void (*pDtor)(void*))
{
    __try
    {
        while (--count >= 0)
        {
            ptr = static_cast<char*>(ptr) - size;
            (*pDtor)(ptr);
        }
    }
    __except (ArrayUnwindFilter(GetExceptionInformation()))
    {
    }
}
