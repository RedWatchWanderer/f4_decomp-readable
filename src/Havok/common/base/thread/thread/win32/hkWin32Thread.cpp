// Functions of Havok/common/base/thread/thread/win32/hkWin32Thread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e1a0
namespace ns_hkThread_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkThread_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkThread_ctor

// @f4 0x14174e1c0
namespace ns_hkThread_dtor {
void hkThread_joinThread();

void hkThread_dtor(void)
{
    hkThread_joinThread();
    return;
}
}   // namespace ns_hkThread_dtor

// @f4 0x14174e1d0
namespace ns_hkThread_startThread {
struct ThreadState
{
    void* handle;
    uint64_t threadId;
};

struct ThreadStatus
{
    int32_t code;
};

ThreadStatus* hkThread_startThread(ThreadState* state, ThreadStatus* status, LPTHREAD_START_ROUTINE startAddress, void* parameter, uint32_t reserved, int32_t stackSize)
{
    HANDLE handle = CreateThread(0, (SIZE_T)stackSize, startAddress, parameter, 0, (LPDWORD)&stackSize);
    state->handle = handle;
    if (handle == 0)
    {
        status->code = 1;
    }
    else
    {
        status->code = 0;
        state->threadId = (uint32_t)stackSize;
    }
    return status;
}
}   // namespace ns_hkThread_startThread

// @f4 0x14174e240
namespace ns_hkThread_joinThread {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void hkThread_joinThread(int64_t *argument1)
{
  if (*argument1 != 0) {
    WaitForSingleObject((void *)(*argument1), (uint32_t)(0xffffffff));
    CloseHandle((void *)(*argument1));
    *argument1 = 0;
  }
  return;
}
}   // namespace ns_hkThread_joinThread

// @f4 0x14174e280
namespace ns_hkThread_getStatus {
struct ThreadState
{
    void* handle;
};

uint32_t hkThread_getStatus(ThreadState* state)
{
    void* handle = state->handle;
    if (handle == 0)
        return (uint32_t)handle + 2;

    DWORD exitCode;
    GetExitCodeThread(handle, &exitCode);

    return exitCode == 0x103;
}
}   // namespace ns_hkThread_getStatus

// @f4 0x14174e2e0
namespace ns_hkThread_getMyThreadId {
// src: PC_PDB_2019 0x14174e2e0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// Thread utilities of the engine.
class hkThread
{
public:
    static size_t getMyThreadId();
};

// src: PC_PDB_2019 0x14174e2e0
size_t hkThread::getMyThreadId()
{
    return static_cast<size_t>(GetCurrentThreadId());
}
}   // namespace ns_hkThread_getMyThreadId
