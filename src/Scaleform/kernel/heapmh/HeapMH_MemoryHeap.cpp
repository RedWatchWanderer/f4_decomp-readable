// Functions of Scaleform/kernel/heapmh/HeapMH_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14203a0b0
namespace ns_Scaleform_MemoryHeapMH_GetUsedSpace {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* lock);

struct LockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        EnterCriticalSection(lock);
    }

    void Leave()
    {
        LeaveCriticalSection(lock);
    }
};

struct SharedObject;

struct SharedState
{
    unsigned char stateBeforeObject[0x238];
    SharedObject* object;
};

struct LockedState
{
    unsigned char stateBeforeLock[0x98];
    CriticalSection lock;
    uint64_t stateAfterLock;
    SharedState* sharedState;

    SharedObject* Scaleform_MemoryHeapMH_GetUsedSpace();
};

SharedObject* LockedState::Scaleform_MemoryHeapMH_GetUsedSpace()
{
    LockScope scope;
    scope.Enter(&lock);
    SharedObject* object = sharedState->object;
    scope.Leave();
    return object;
}
}   // namespace ns_Scaleform_MemoryHeapMH_GetUsedSpace

// @f4 0x14203a300
namespace ns_Scaleform_MemoryHeapMH_Release {
// Scaleform::MemoryHeapMH::Release()
// src: PC_PDB_2019 0x14203a300 (Scaleform/Kernel/HeapMH/HeapMH_MemoryHeap.cpp)
// Drops a reference under the parent's heap lock and the root lock; the last one destroys the heap, unlinks it
// from the parent's child list and hands it back to the root, then releases the parent.

struct RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (Lock over a critical section, with a scoped Locker)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        // src: Scaleform SDK (MemoryHeap::HeapDesc)
        struct HeapDesc
        {
            unsigned Flags;      // 38
            UPInt MinAlign;      // 40
            UPInt Granularity;   // 48
            UPInt Reserve;       // 50
            UPInt Threshold;     // 58
            UPInt Limit;         // 60
            UPInt HeapId;        // 68
            UPInt Arena;         // 70
        };

        // src: Scaleform SDK (MemoryHeap::HeapInfo)
        struct HeapInfo
        {
            HeapDesc Desc;          // 38
            MemoryHeap* pParent;    // 78
            char* pName;            // 80
        };

        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const void* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const void* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) throw();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr) throw();
        virtual UPInt GetUsableSize(const void* ptr) throw();
        virtual void* AllocSysDirect(UPInt size) throw();
        virtual void FreeSysDirect(void* ptr, UPInt size) throw();
        virtual bool GetStats(void* bag) throw();
        virtual UPInt GetFootprint() const throw();
        virtual UPInt GetTotalFootprint() const throw();
        virtual UPInt GetUsedSpace() const throw();
        virtual UPInt GetTotalUsedSpace() const throw();
        virtual void GetRootStats(void* stats) throw();
        virtual void VisitMem(void* visitor, unsigned flags) throw();
        virtual void VisitRootSegments(void* visitor) throw();
        virtual void VisitHeapSegments(void* visitor) const throw();
        virtual void SetTracer(void* tracer) throw();
        virtual void ultimateCheck() throw();
        virtual void releaseCachedMem() throw();
        virtual bool dumpMemoryLeaks() throw();
        virtual void destroyItself() throw();

        // ListNode<MemoryHeap>
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
        }

        MemoryHeap* pPrev;          // 08
        MemoryHeap* pNext;          // 10
        UPInt SelfSize;             // 18
        volatile unsigned RefCount; // 20
        UPInt OwnerThreadId;        // 28
        void* pAutoRelease;         // 30
        HeapInfo Info;              // 38
        MemoryHeap* pChildPrev;     // 88 ChildHeaps root
        MemoryHeap* pChildNext;     // 90
        Lock HeapLock;              // 98
    };

    class MemoryHeapMH;

namespace HeapMH
{
    // src: Scaleform SDK (RootMH, reduced)
    class RootMH
    {
    public:
        Lock* GetLock() { return &RootLock; }
        void DestroyHeap(MemoryHeapMH* heap) throw();

        void* pSysAlloc;    // 00
        Lock RootLock;      // 08
    };
}

    // src: PC_PDB_2019 (MemoryHeapMH)
    class MemoryHeapMH : public MemoryHeap
    {
    public:
        virtual void Release() throw();

        void* pEngine;        // c8
        void* pDebugStorage;  // d0
    };
}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;   // Scaleform::HeapMH::GlobalRootMH

namespace Scaleform
{
    void MemoryHeapMH::Release()
    {
        MemoryHeap* parent = Info.pParent;
        if (parent)
        {
            {
                Lock::Locker parentLock(&parent->HeapLock);
                Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
                if (--RefCount == 0)
                {
                    destroyItself();
                    RemoveNode();
                    Scaleform_HeapMH_GlobalRootMH->DestroyHeap(this);
                }
                else
                {
                    parent = 0;
                }
            }
            if (parent)
                parent->Release();
        }
        else
        {
            Lock::Locker rootLock(Scaleform_HeapMH_GlobalRootMH->GetLock());
            --RefCount;
        }
    }
}
}   // namespace ns_Scaleform_MemoryHeapMH_Release

// @f4 0x14203a4a0
namespace ns_Scaleform_MemoryHeapMH_SetLimit {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::SetLimit
// src: PC_PDB_2019 0x14203a4a0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace HeapMH {

class AllocEngineMH
{
public:
    UPInt SetLimit(UPInt lim)  { return Limit = lim; }
    UPInt GetFootprint() const { return Footprint; }
private:
    char  pad0[0x230];
    UPInt Footprint;
    char  pad1[8];
    UPInt Limit;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimit(UPInt newLimit);
private:
    char                        pad0[0x58];
    struct { struct { UPInt Limit; } Desc; } Info;
    char                        pad1[0x30];
    Lock                        HeapLock;
    char                        pad2[8];
    HeapMH::AllocEngineMH*      pEngine;
};

void MemoryHeapMH::SetLimit(UPInt newLimit)
{
    Lock::Locker locker(&HeapLock);
    if (newLimit < Info.Desc.Limit)
    {
        if (newLimit < pEngine->GetFootprint())
            newLimit = pEngine->GetFootprint();
    }
    Info.Desc.Limit = pEngine->SetLimit(newLimit);
}

}
}   // namespace ns_Scaleform_MemoryHeapMH_SetLimit

// @f4 0x14203a520
namespace ns_Scaleform_MemoryHeapMH_SetLimitHandler {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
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

// @f4 0x14203a570
namespace ns_Scaleform_MemoryHeapMH_SetTracer {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_SetTracer()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_SetTracer

// @f4 0x14203a580
namespace ns_Scaleform_Lock_Unlock {
extern void (*imp_LeaveCriticalSection)(void);

void Scaleform_Lock_Unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}
}   // namespace ns_Scaleform_Lock_Unlock

// @f4 0x14203a590
namespace ns_Scaleform_LockSafe_Unlock {
extern void (*imp_LeaveCriticalSection)(void);

void Scaleform_LockSafe_Unlock(void)
{
    imp_LeaveCriticalSection();
    return;
}
}   // namespace ns_Scaleform_LockSafe_Unlock

// @f4 0x14203a5a0
namespace ns_Scaleform_MemoryHeapMH_VisitHeapSegments {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitHeapSegments()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_VisitHeapSegments

// @f4 0x14203a5b0
namespace ns_Scaleform_MemoryHeapMH_VisitMem {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitMem()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_VisitMem

// @f4 0x14203a5c0
namespace ns_Scaleform_MemoryHeapMH_VisitRootSegments {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_VisitRootSegments()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_VisitRootSegments

// @f4 0x14203a5d0
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap {
void Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool(void* target, void* first, void* second, void* scratch, bool flag);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool on the object's target (+0xC8) with its fourth and fifth arguments, a scratch buffer and the flag.
void Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap(const char* object, void* unused1, void* unused2, void* first, void* second, void* unused3, bool flag)
{
    char scratch[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool(*reinterpret_cast<void* const*>(object + 0xC8), first, second, scratch, flag);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap

// @f4 0x14203a610
namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2 {
// Forwards a request to the record's handler.  src: traced callee
extern "C" void Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_Scaleform_HeapMH_PageInfoMH_bool(void* handler, void* request, void* storage, uint8_t flag);

// The object that owns the handler at +0xc8.  src: reasoned name
struct RequestOwner {
    char pad00[0xc8];
    void* handler;   // +0x0c8
};

// Runs one request through the owner's handler, passing a scratch buffer.
// src: reasoned name
void Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2(RequestOwner* self, void* arg2, void* arg3, void* request,
                   void* unused, uint8_t flag)
{
    char storage[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_Scaleform_HeapMH_PageInfoMH_bool(self->handler, request, storage, flag);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_HeapMH_MemoryHeap_2

// @f4 0x14203a640
namespace ns_Scaleform_MemoryHeapMH_allocMem_u_int64_u_int64_Scaleform_AllocInfo_bool {
void Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool(void* target, void* first, void* second, void* scratch, bool flag);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool on the object's target (+0xC8) with the two arguments, a scratch buffer and the flag.
void Scaleform_MemoryHeapMH_allocMem_u_int64_u_int64_Scaleform_AllocInfo_bool(const char* object, void* first, void* second, void* unused, bool flag)
{
    char scratch[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_u_int64_Scaleform_HeapMH_PageInfoMH_bool(*reinterpret_cast<void* const*>(object + 0xC8), first, second, scratch, flag);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_u_int64_u_int64_Scaleform_AllocInfo_bool

// @f4 0x14203a670
namespace ns_Scaleform_MemoryHeapMH_allocMem_u_int64_Scaleform_AllocInfo_bool {
void Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_Scaleform_HeapMH_PageInfoMH_bool(void* target, void* argument, void* scratch);

// Calls Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_Scaleform_HeapMH_PageInfoMH_bool on the object's target (+0xC8) with the argument and a scratch buffer on the stack.
void Scaleform_MemoryHeapMH_allocMem_u_int64_Scaleform_AllocInfo_bool(const char* object, void* argument)
{
    char scratch[0x20];
    Scaleform_HeapMH_AllocEngineMH_Alloc_u_int64_Scaleform_HeapMH_PageInfoMH_bool(*reinterpret_cast<void* const*>(object + 0xC8), argument, scratch);
}
}   // namespace ns_Scaleform_MemoryHeapMH_allocMem_u_int64_Scaleform_AllocInfo_bool

// @f4 0x14203a690
namespace ns_Scaleform_MemoryHeapMH_checkIntegrity {
// Does nothing (an empty override or callback).
void Scaleform_MemoryHeapMH_checkIntegrity()
{
}
}   // namespace ns_Scaleform_MemoryHeapMH_checkIntegrity

// @f4 0x14203a6a0
namespace ns_Scaleform_MemoryHeapMH_destroyItself {
class ListNode;

struct ListLink {
    ListNode* prev;
    ListNode* next;
};

class NodeBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void Release();
};

class ListNode : public NodeBase, public ListLink {
};

struct NodeManager;
extern NodeManager* Scaleform_HeapMH_GlobalRootMH;
struct NodeOwner;
void Scaleform_HeapMH_RootMH_DestroyHeap(NodeManager* manager, NodeOwner* owner);

struct NodeOwner {
    void Scaleform_MemoryHeapMH_destroyItself();

    uint8_t unk00[0x88];
    ListLink nodes;
};

// Releases every node, then unregisters.
void NodeOwner::Scaleform_MemoryHeapMH_destroyItself() {
    ListNode* node = nodes.next;
    ListLink* sentinel = &nodes;
    while (node != static_cast<ListNode*>(sentinel)) {
        ListNode* next = node->next;
        node->Release();
        node = next;
    }
    Scaleform_HeapMH_RootMH_DestroyHeap(Scaleform_HeapMH_GlobalRootMH, this);
}
}   // namespace ns_Scaleform_MemoryHeapMH_destroyItself

// @f4 0x14203a710
namespace ns_Scaleform_MemoryHeapMH_dumpMemoryLeaks {
// Always false (a trivial override).
bool Scaleform_MemoryHeapMH_dumpMemoryLeaks()
{
    return false;
}
}   // namespace ns_Scaleform_MemoryHeapMH_dumpMemoryLeaks

// @f4 0x14203a890
namespace ns_Scaleform_SysAlloc_initHeapEngine {
extern unsigned char HeapRootMemMH[];
extern void* Scaleform_HeapMH_GlobalRootMH;
void* Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc(void*);
void Scaleform_HeapMH_RootMH_ctor(void*, void*);

bool Scaleform_SysAlloc_initHeapEngine(void* apArg1, void* apArg2)
{
    if (Scaleform_HeapMH_GlobalRootMH == 0)
    {
        Scaleform_HeapMH_RootMH_ctor(HeapRootMemMH, apArg1);
    }
    return (Scaleform_MemoryHeap_CreateRootHeapMH_Scaleform_MemoryHeap_HeapDesc(apArg2) != 0);
}
}   // namespace ns_Scaleform_SysAlloc_initHeapEngine

// @f4 0x14203a8d0
namespace ns_Scaleform_MemoryHeapMH_reallocMem_Scaleform_HeapMH_NodeMH_void_u_int64_bool {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

namespace HeapMH {

struct NodeMH;

struct PageInfoMH
{
    uint8_t unknown000[0x20];
};

class AllocEngineMH
{
public:
    void* ReallocInNode(NodeMH* node, void* oldPtr, uint64_t newSize, PageInfoMH* pageInfo, bool canMove);
};

}

class MemoryHeapMH
{
public:
    uint8_t unknown000[0xc8];
    Scaleform::HeapMH::AllocEngineMH* allocator;
};

}

void* Scaleform_MemoryHeapMH_reallocMem(Scaleform::MemoryHeapMH* object, Scaleform::HeapMH::NodeMH* node, void* oldPtr, uint64_t newSize, bool canMove)
{
    Scaleform::HeapMH::PageInfoMH pageInfo;
    return object->allocator->ReallocInNode(node, oldPtr, newSize, &pageInfo, canMove);
}
}   // namespace ns_Scaleform_MemoryHeapMH_reallocMem_Scaleform_HeapMH_NodeMH_void_u_int64_bool

// @f4 0x14203a9e0
namespace ns_Scaleform_MemoryHeapMH_releaseCachedMem {
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapMH_releaseCachedMem() {
}
}   // namespace ns_Scaleform_MemoryHeapMH_releaseCachedMem

// @f4 0x14203a9f0
namespace ns_Scaleform_SysAlloc_shutdownHeapEngine {
extern void* Scaleform_HeapMH_GlobalRootMH;

bool Scaleform_MemoryHeap_ReleaseRootHeapMH();
void Scaleform_HeapMH_RootMH_dtor(void* ptr);

bool Scaleform_SysAlloc_shutdownHeapEngine()
{
    bool result = Scaleform_MemoryHeap_ReleaseRootHeapMH();
    void* ptr = Scaleform_HeapMH_GlobalRootMH;
    if (ptr != 0) {
        Scaleform_HeapMH_RootMH_dtor(ptr);
        Scaleform_HeapMH_GlobalRootMH = 0;
    }
    return result;
}
}   // namespace ns_Scaleform_SysAlloc_shutdownHeapEngine

// @f4 0x14203aa30
namespace ns_Scaleform_MemoryHeapMH_ultimateCheck {
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapMH_ultimateCheck() {
}
}   // namespace ns_Scaleform_MemoryHeapMH_ultimateCheck
