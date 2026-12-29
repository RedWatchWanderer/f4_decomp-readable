// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14203a520
namespace ns_Scaleform_MemoryHeapMH_SetLimitHandler {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);

class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

namespace Scaleform
{
// Scaleform's critical-section lock and its scoped locker.
class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock)
        {
            pLock = plock;
            pLock->DoLock();
        }
        ~Locker() { pLock->Unlock(); }
    };

private:
    _RTL_CRITICAL_SECTION cs;
};

namespace HeapMH
{
class AllocEngineMH
{
public:
    void SetLimitHandler(void* handler) { *(void**)((char*)this + 0x248) = handler; }   // pLimHandler at +0x248
};
}

class MemoryHeap
{
public:
    struct LimitHandler;

    virtual void SetLimitHandler(LimitHandler* handler);
};

// src: PC_PDB_2019 (HeapLock at +0x98, pEngine at +0xc8)
class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimitHandler(LimitHandler* handler);

private:
    Lock& GetHeapLock() { return *(Lock*)((char*)this + 0x98); }
    HeapMH::AllocEngineMH* GetEngine() const { return *(HeapMH::AllocEngineMH* const*)((const char*)this + 0xc8); }
};

// src: PC_PDB_2019 0x14203a520
void MemoryHeapMH::SetLimitHandler(LimitHandler* handler)
{
    Lock::Locker lock(&GetHeapLock());
    GetEngine()->SetLimitHandler(handler);
}
}
}   // namespace ns_Scaleform_MemoryHeapMH_SetLimitHandler
